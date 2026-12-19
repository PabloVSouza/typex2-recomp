// The documentation site (GitHub Pages, .github/workflows/pages.yml): docs/*.md in English, docs/<lang>/*.md in the launcher's other
// languages (tools/docs_i18n.sh lists those behind their English page), each with its sidebar
// from its _Sidebar.md.
//   cd docs && npm install && npm run dev
import { existsSync, readdirSync, readFileSync } from "node:fs";
import { posix } from "node:path";
import { fileURLToPath } from "node:url";
import { defineConfig, type DefaultTheme, type LocaleSpecificConfig } from "vitepress";

const repo = "https://github.com/PabloVSouza/typex2-recomp";
const docs = fileURLToPath(new URL("..", import.meta.url));

/** The launcher's languages (launcher/src/i18n/locales), English at the root. */
const LANGS: Record<string, { label: string; ui: Partial<DefaultTheme.Config> }> = {
  de: {
    label: "Deutsch",
    ui: { outline: { label: "Auf dieser Seite" }, docFooter: { prev: "Zurück", next: "Weiter" }, editLink: { pattern: "", text: "Diese Seite bearbeiten" }, lastUpdated: { text: "Zuletzt aktualisiert" }, returnToTopLabel: "Nach oben", sidebarMenuLabel: "Menü", darkModeSwitchLabel: "Darstellung", langMenuLabel: "Sprache" },
  },
  es: {
    label: "Español",
    ui: { outline: { label: "En esta página" }, docFooter: { prev: "Anterior", next: "Siguiente" }, editLink: { pattern: "", text: "Editar esta página" }, lastUpdated: { text: "Última actualización" }, returnToTopLabel: "Volver arriba", sidebarMenuLabel: "Menú", darkModeSwitchLabel: "Apariencia", langMenuLabel: "Idioma" },
  },
  fr: {
    label: "Français",
    ui: { outline: { label: "Sur cette page" }, docFooter: { prev: "Précédent", next: "Suivant" }, editLink: { pattern: "", text: "Modifier cette page" }, lastUpdated: { text: "Dernière mise à jour" }, returnToTopLabel: "Retour en haut", sidebarMenuLabel: "Menu", darkModeSwitchLabel: "Apparence", langMenuLabel: "Langue" },
  },
  ja: {
    label: "日本語",
    ui: { outline: { label: "このページの内容" }, docFooter: { prev: "前へ", next: "次へ" }, editLink: { pattern: "", text: "このページを編集" }, lastUpdated: { text: "最終更新" }, returnToTopLabel: "トップへ戻る", sidebarMenuLabel: "メニュー", darkModeSwitchLabel: "外観", langMenuLabel: "言語" },
  },
  ko: {
    label: "한국어",
    ui: { outline: { label: "이 페이지의 내용" }, docFooter: { prev: "이전", next: "다음" }, editLink: { pattern: "", text: "이 페이지 편집" }, lastUpdated: { text: "마지막 업데이트" }, returnToTopLabel: "맨 위로", sidebarMenuLabel: "메뉴", darkModeSwitchLabel: "테마", langMenuLabel: "언어" },
  },
  "pt-BR": {
    label: "Português (Brasil)",
    ui: { outline: { label: "Nesta página" }, docFooter: { prev: "Anterior", next: "Próxima" }, editLink: { pattern: "", text: "Editar esta página" }, lastUpdated: { text: "Atualizado em" }, returnToTopLabel: "Voltar ao topo", sidebarMenuLabel: "Menu", darkModeSwitchLabel: "Aparência", langMenuLabel: "Idioma" },
  },
  "pt-PT": {
    label: "Português (Portugal)",
    ui: { outline: { label: "Nesta página" }, docFooter: { prev: "Anterior", next: "Seguinte" }, editLink: { pattern: "", text: "Editar esta página" }, lastUpdated: { text: "Atualizado em" }, returnToTopLabel: "Voltar ao topo", sidebarMenuLabel: "Menu", darkModeSwitchLabel: "Aspeto", langMenuLabel: "Idioma" },
  },
  "zh-CN": {
    label: "简体中文",
    ui: { outline: { label: "本页内容" }, docFooter: { prev: "上一页", next: "下一页" }, editLink: { pattern: "", text: "编辑此页" }, lastUpdated: { text: "最后更新" }, returnToTopLabel: "返回顶部", sidebarMenuLabel: "菜单", darkModeSwitchLabel: "外观", langMenuLabel: "语言" },
  },
};

/** A language's sidebar from its _Sidebar.md: **Group** lines, then "- [Title](Page.md)" items. */
function sidebar(dir: string): DefaultTheme.SidebarItem[] {
  const prefix = dir ? `/${dir}/` : "/";
  const groups: DefaultTheme.SidebarItem[] = [];
  for (const line of readFileSync(`${docs}/${dir ? `${dir}/` : ""}_Sidebar.md`, "utf8").split("\n")) {
    const link = line.match(/\[([^\]]+)\]\(([^)]+)\.md\)/);
    // ../Page.md in a translated sidebar: an English-only page
    const page = link && (link[2] === "Home" ? prefix : link[2].startsWith("../") ? `/${link[2].slice(3)}` : `${prefix}${link[2]}`);
    if (/^\*\*[^[]+\*\*$/.test(line.trim())) groups.push({ text: line.trim().slice(2, -2), items: [] });
    else if (link && line.trim().startsWith("-")) groups.at(-1)?.items?.push({ text: link[1], link: page! });
    else if (link) groups.push({ text: link[1], link: page! });
  }
  return groups;
}

const nav = (download: string): DefaultTheme.NavItem[] => [
  { text: download, link: `${repo}/releases/latest` },
  { text: "Discord", link: "https://discord.gg/bEQYMsEe9A" },
];
const DOWNLOAD: Record<string, string> = { de: "Download", es: "Descargar", fr: "Télécharger", ja: "ダウンロード", ko: "다운로드", "pt-BR": "Baixar", "pt-PT": "Transferir", "zh-CN": "下载" };

/** Pages shown in English only, the same files as at the repository's root (each includes its root file):
 *  the translated sidebars link to them. tools/docs_i18n.sh skips them too. */
const ENGLISH_ONLY = ["Changelog.md", "Third-Party.md", "Contributors.md"];

/** The languages on the site: those with every English page translated. A language still being
 *  translated stays in its folder, out of the site, until its last page is there. */
const pages = readdirSync(docs).filter((f) => f.endsWith(".md") && !ENGLISH_ONLY.includes(f));
const translated = Object.keys(LANGS).filter((l) => pages.every((p) => existsSync(`${docs}/${l}/${p}`)));
const unfinished = Object.keys(LANGS).filter((l) => !translated.includes(l));
const locales: Record<string, LocaleSpecificConfig<DefaultTheme.Config> & { label: string }> = {
  root: { label: "English", lang: "en", themeConfig: { sidebar: sidebar(""), nav: nav("Download") } },
};
for (const l of translated)
  locales[l] = {
    label: LANGS[l].label,
    lang: l,
    link: `/${l}/`,
    themeConfig: {
      ...LANGS[l].ui,
      editLink: { pattern: `${repo}/edit/main/docs/:path`, text: (LANGS[l].ui.editLink as { text: string }).text },
      sidebar: sidebar(l),
      nav: nav(DOWNLOAD[l]),
    },
  };

export default defineConfig({
  title: "typex2-recomp",
  description: "Taito Type X / X2 arcade games recompiled to native code for macOS, Android, Windows and Linux",
  base: "/",
  cleanUrls: true,
  lastUpdated: true,
  // each language's home page is its index; release notes and the sidebars are no pages
  rewrites: Object.fromEntries([["Home.md", "index.md"], ...translated.map((l) => [`${l}/Home.md`, `${l}/index.md`])]),
  srcExclude: ["**/_Sidebar.md", "releases/**", "node_modules/**", ...unfinished.map((l) => `${l}/**`)],
  head: [["link", { rel: "icon", href: "/favicon.png" }]],
  markdown: {
    config(md) {
      // links out of docs/ (../README.md from a page, ../../README.md from a translation) go to the
      // repository
      md.core.ruler.push("repo-links", (state) => {
        const rel = (state.env as { relativePath?: string }).relativePath ?? "";
        const dir = posix.dirname(rel);
        const fromRoot = ENGLISH_ONLY.includes(rel); // their text is the root file's: links are relative to the root
        for (const block of state.tokens)
          for (const t of block.children ?? []) {
            let href = t.type === "link_open" ? t.attrGet("href") : null;
            if (fromRoot && href && !/^([a-z]+:|#)/.test(href))
              t.attrSet("href", (href = href.startsWith("docs/") ? href.slice(5) : `../${href}`));
            // links resolve against the rewritten paths: Home.md (the translations' notice) is index.md
            if (href && !/^[a-z]+:/.test(href) && /(^|\/)Home\.md(#|$)/.test(href))
              t.attrSet("href", (href = href.replace(/(^|\/)Home\.md(#|$)/, "$1index.md$2")));
            if (!href?.startsWith("../")) continue;
            const path = posix.normalize(posix.join(dir, href));
            if (path.startsWith("../")) t.attrSet("href", `${repo}/blob/main/${path.slice(3)}`);
          }
      });
    },
  },
  locales,
  themeConfig: {
    socialLinks: [{ icon: "github", link: repo }],
    editLink: { pattern: `${repo}/edit/main/docs/:path` },
    search: { provider: "local" },
    outline: "deep",
  },
});
