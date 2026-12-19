#!/bin/sh
# Lists the documentation's translations (docs/<lang>/*.md: Spanish, French, both Portuguese, German,
# Japanese, Korean, Simplified Chinese) that are missing or behind their English page (docs/*.md).
# Each translation starts with
#   <!-- translated from docs/<Page>.md at <commit> -->
# naming the English page's commit it follows; after updating a translation, set it to the commit
# of the English page it now matches (git log -1 --format=%h -- docs/<Page>.md), then run `stamp`.
# Under its title each translation carries a notice (marked <!-- i18n-notice -->): the date of that
# English commit, a warning that the page may be out of date, and a link to the English page.
#   tools/docs_i18n.sh [lang...]         exit status 1 when something is missing, behind or unstamped
#   tools/docs_i18n.sh stamp [lang...]   writes or updates the notices
set -eu
cd "$(dirname "$0")/.."
stamp=0
if [ "${1:-}" = stamp ]; then stamp=1; shift; fi
langs=${*:-es fr pt-BR pt-PT de ja ko zh-CN}
status=0

# The notice for language $1, English page $2, date $3.
notice() {
    l="](../$2)"
    case $1 in
    es) t="**Traducción a fecha de $3.** Puede que esta página no esté al día: la [página en inglés${l} es la referencia más precisa y actual." ;;
    fr) t="**Traduction à la date du $3.** Cette page n'est peut-être pas à jour : la [page en anglais${l} est la référence la plus exacte et la plus récente." ;;
    pt-BR) t="**Tradução de $3.** Esta página pode estar desatualizada: a [página em inglês${l} é a referência mais precisa e atual." ;;
    pt-PT) t="**Tradução de $3.** Esta página pode estar desatualizada: a [página em inglês${l} é a referência mais exata e atual." ;;
    de) t="**Übersetzung vom Stand $3.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite${l} ist die genaueste und aktuellste Quelle." ;;
    ja) t="**$3 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ${l}を参照してください。" ;;
    ko) t="**$3 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지${l}를 참고하세요." ;;
    zh-CN) t="**本译文对应 $3 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面${l}。" ;;
    *) t="**Translation as of $3.** This page may be out of date: the [English page${l} is the most accurate and current." ;;
    esac
    echo "> $t <!-- i18n-notice -->"
}

for lang in $langs; do
    for en in docs/*.md; do
        page=$(basename "$en")
        tr="docs/$lang/$page"
        case $page in Changelog.md | Contributors.md | Third-Party.md) continue ;; esac # English only (docs/.vitepress/config.mts)
        if [ ! -f "$tr" ]; then
            echo "$lang: missing $page"
            status=1
            continue
        fi
        [ "$page" = _Sidebar.md ] && continue # navigation: checked by the site's build (dead links)
        base=$(sed -n '1s/^<!-- translated from docs\/[^ ]* at \([0-9a-f]*\) -->$/\1/p' "$tr")
        if [ -z "$base" ]; then
            echo "$lang: $page has no 'translated from' line"
            status=1
            continue
        elif ! git cat-file -e "$base^{commit}" 2>/dev/null; then
            echo "$lang: $page names an unknown commit $base"
            status=1
            continue
        elif [ -n "$(git log --format=%h "$base..HEAD" -- "$en")" ]; then
            echo "$lang: $page is behind docs/$page (changed since $base: $(git log --format=%h "$base..HEAD" -- "$en" | tr '\n' ' '))"
            status=1
        fi
        want=$(notice "$lang" "$page" "$(git log -1 --format=%cs "$base")")
        if [ $stamp = 1 ]; then
            # drop the old notice (and the blank line after it), put the new one after the title
            awk -v n="$want" '
                skip && $0 == "" { skip = 0; next }
                skip = 0
                /<!-- i18n-notice -->$/ { skip = 1; next }
                { print }
                !done && /^# / { getline nl; print nl; print n; print ""; if (nl != "") print "?"; done = 1 }
            ' "$tr" > "$tr.tmp" && mv "$tr.tmp" "$tr"
        elif ! grep -qxF -- "$want" "$tr"; then
            echo "$lang: $page has no current notice (run tools/docs_i18n.sh stamp)"
            status=1
        fi
    done
done
[ $status = 0 ] && echo "docs_i18n: every translation is current"
exit $status
