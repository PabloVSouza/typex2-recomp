# Contributing

Thanks for wanting to make typex2-recomp better. If you changed something for
yourself (a button layout, a fix for your device, a translation, a new game),
please send it here as a pull request, even if it's small or unfinished.

## Why send it upstream instead of keeping a fork

- **Players get it.** Most people play through the official launcher, the
  Android app and the RetroArch core, all built from this repository. A change
  that lives only in a fork reaches only the people who build that fork.
- **You stop maintaining it alone.** `main` moves fast (often several commits a
  day). A fork falls behind within days and has to be rebased by hand. Once
  your change is merged, it's kept working through every later refactor.
- **It gets tested on real hardware.** Changes are checked on the maintainer's
  Mac and Android tablet, with the standalone player and RetroArch, across the
  games they could affect.
- **You get credit.** Your commits keep your name in the history, and the
  release notes thank you for what you added.

## What's welcome

Anything that helps players, for example:

- bug fixes, and fixes for a device or OS the maintainer doesn't have;
- controls: a stick or pad layout, a game's button map, keyboard defaults;
- a game that doesn't run yet ([Porting a game](docs/Porting-a-Game.md));
- performance work, with measurements;
- translations of the launcher (`launcher/src/i18n/locales/`) or the
  documentation (`docs/<lang>/`), and fixes to either;
- documentation: anything you had to work out that the docs didn't tell you.

**For bigger changes, ask first** in an
[issue](https://github.com/PabloVSouza/typex2-recomp/issues) or on
[Discord](https://discord.gg/bEQYMsEe9A). What you need may already exist as a
setting (button layouts, for example, are configurable per game through
`X2_PAD`, `X2_KEYS` and the launcher's Controllers page:
[Controls](docs/Controls.md)), or there may be a way to do it that fits
every game and platform. A short conversation first saves you a rewrite later.

## How

1. Fork, then make a branch from an up-to-date `main`.
2. Build and run it: [Building from source](docs/Building.md). The games are
   your own; nothing from them goes into the repository.
3. Test what you changed, on what you have. Say in the pull request what you
   tested and where (game, platform, standalone or RetroArch). Not having an
   Android device or a Mac is fine: the maintainer tests those.
4. Open the pull request. **Drafts are welcome**: if you're stuck, open it
   anyway and say where. Review is about getting it in, not about turning it
   away.

AI-assisted work is fine. [`CLAUDE.md`](CLAUDE.md) (also `AGENTS.md`) holds the
project's working rules and is written so coding agents can follow it too.

## The few hard rules

These come from [`CLAUDE.md`](CLAUDE.md); a pull request that breaks one can't
be merged as is, but we'll help you fix it.

- **Nothing copyrighted from the games**, ever: no executables, assets, dumps,
  generated code (`games/*/gen/`) or decryption keys. Screenshots of a game
  running are fine in the docs.
- **No Python** anywhere, scripts included. The recompiler and tools are C++20,
  the runtime C, the launcher Rust and TypeScript; shell is fine for small
  scripts.
- **The three renderers stay equal.** A rendering feature or fix goes into
  Metal, Vulkan and OpenGL / GLES together. If you can only test one, say so,
  and the others can be done in review.
- **New dependencies must be GPL-compatible** and get a row in
  [`THIRD-PARTY.md`](THIRD-PARTY.md).
- **Style:** `.clang-format` on the lines you add or change only
  (`tools/lint.sh fix`); don't reformat code you didn't touch. In the launcher,
  `npm run check` must pass.
- **Docs and changelog:** a change players will notice gets a line in the top
  section of [`CHANGELOG.md`](CHANGELOG.md) and an update to the pages it
  affects in `docs/`. The English page is enough: translations can follow.

## License

The project is GPL-3.0-or-later ([`LICENSE`](LICENSE)). By sending a pull
request you agree that your contribution is released under the same license.
There's no contributor agreement to sign.
