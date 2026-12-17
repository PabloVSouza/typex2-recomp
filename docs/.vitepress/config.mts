// The documentation site (GitHub Pages, .github/workflows/pages.yml) from the same pages as the
// wiki (tools/wiki_sync.sh): docs/*.md, its navigation from docs/_Sidebar.md.
//   cd docs && npm install && npm run dev
import { readFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { defineConfig, type DefaultTheme } from "vitepress";

const repo = "https://github.com/PabloVSouza/typex2-recomp";
const docs = fileURLToPath(new URL("..", import.meta.url));

/** The wiki's sidebar as the site's: **Group** lines, then "- [Title](Page.md)" items. */
function sidebar(): DefaultTheme.SidebarItem[] {
  const groups: DefaultTheme.SidebarItem[] = [];
  for (const line of readFileSync(`${docs}/_Sidebar.md`, "utf8").split("\n")) {
    const link = line.match(/\[([^\]]+)\]\(([^)]+)\.md\)/);
    const page = link && (link[2] === "Home" ? "/" : `/${link[2]}`);
    if (/^\*\*[^[]+\*\*$/.test(line.trim())) groups.push({ text: line.trim().slice(2, -2), items: [] });
    else if (link && line.trim().startsWith("-")) groups.at(-1)?.items?.push({ text: link[1], link: page! });
    else if (link) groups.push({ text: link[1], link: page! });
  }
  return groups;
}

export default defineConfig({
  title: "typex2-recomp",
  description: "Taito Type X / X2 arcade games recompiled to native code for macOS, Android, Windows and Linux",
  base: "/typex2-recomp/",
  cleanUrls: true,
  lastUpdated: true,
  // the wiki's home page is the site's index; release notes and the wiki's sidebar are no pages
  rewrites: { "Home.md": "index.md" },
  srcExclude: ["_Sidebar.md", "releases/**", "node_modules/**"],
  head: [["link", { rel: "icon", href: "/typex2-recomp/favicon.png" }]],
  markdown: {
    config(md) {
      // links out of docs/ (../README.md, ../runtime/...) go to the repository, as on the wiki
      md.core.ruler.push("repo-links", (state) => {
        for (const block of state.tokens)
          for (const t of block.children ?? []) {
            const href = t.type === "link_open" ? t.attrGet("href") : null;
            if (href?.startsWith("../")) t.attrSet("href", `${repo}/blob/main/${href.slice(3)}`);
          }
      });
    },
  },
  locales: {
    root: { label: "English", lang: "en" },
  },
  themeConfig: {
    sidebar: sidebar(),
    nav: [
      { text: "Download", link: `${repo}/releases/latest` },
      { text: "Discord", link: "https://discord.gg/bEQYMsEe9A" },
    ],
    socialLinks: [{ icon: "github", link: repo }],
    editLink: { pattern: `${repo}/edit/main/docs/:path` },
    search: { provider: "local" },
    outline: "deep",
  },
});
