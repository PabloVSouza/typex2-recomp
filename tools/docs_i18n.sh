#!/bin/sh
# Lists the documentation's translations (docs/<lang>/*.md, the launcher's languages) that are
# missing or behind their English page (docs/*.md). Each translation starts with
#   <!-- translated from docs/<Page>.md at <commit> -->
# naming the English page's commit it follows; after updating a translation, set it to the commit
# of the English page it now matches (git log -1 --format=%h -- docs/<Page>.md).
#   tools/docs_i18n.sh [lang...]   exit status 1 when something is missing or behind
set -eu
cd "$(dirname "$0")/.."
langs=${*:-de es fr ja ko pt-BR pt-PT zh-CN}
status=0
for lang in $langs; do
    for en in docs/*.md; do
        page=$(basename "$en")
        tr="docs/$lang/$page"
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
        elif ! git cat-file -e "$base^{commit}" 2>/dev/null; then
            echo "$lang: $page names an unknown commit $base"
            status=1
        elif [ -n "$(git log --format=%h "$base..HEAD" -- "$en")" ]; then
            echo "$lang: $page is behind docs/$page (changed since $base: $(git log --format=%h "$base..HEAD" -- "$en" | tr '\n' ' '))"
            status=1
        fi
    done
done
[ $status = 0 ] && echo "docs_i18n: every translation is current"
exit $status
