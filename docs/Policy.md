# Project policy: no piracy

typex2-recomp exists so people can play arcade games they own on the devices
they have. This page sets out the rules the project follows and what it asks
of anyone who builds on it. The code is licensed under
[GPL-3.0-or-later](../LICENSE); this policy does not change that license. It
says how the project itself acts, and how it treats its name and logo, which
the license does not cover.

## What the project does and doesn't do

- **Bring your own games.** The project contains no game code, assets, ROMs,
  BIOS files or recompiled game code, and never will. Every game is
  recompiled on the player's own computer from the player's own copy.
- **No help getting games.** Issues, discussions and the Discord server
  don't share, request or link game files, dumps or download sites. Such
  posts are removed, and bug reports from copies that aren't the player's own
  are not supported.
- **Decryption keys.** Persona 4 Arena's data is encrypted with a key that
  game dumps usually lack. The launcher fetches it from OpenParrot's public
  source and writes it into the player's own game folder, for the player's own
  copy. The project never stores keys; [Decryption keys](Launcher.md#decryption-keys)
  has the details.

## Using the code

The GPL lets anyone use, study, change and share the code. When you
distribute it, changed or not, the GPL requires:

- the complete source of the whole program you ship, under GPL-3.0-or-later.
  A closed launcher, client or app that includes, links or bundles this code
  must publish its own source too;
- the license and copyright notices kept, and the changes you made marked.

## The name and logo

The license gives no rights to the project's names (**typex2-recomp**,
**Type X Recomp**, **Type X2**, as this project's name) or its logo, as
GPL-3.0 section 7(e) allows. The project asks:

- **Factual references are welcome:** "based on typex2-recomp", "uses the
  typex2-recomp runtime", a link to the project.
- **Modified versions you distribute** use a name and logo of their own, and
  don't present themselves as official or endorsed by the project.
- **Never together with game files.** The names and logo may not be used by,
  or to promote, any product, service or platform that distributes, downloads
  or links to game files, ROMs, BIOS files or decryption keys for games its
  users don't own.

## Platforms that distribute games

The project does not cooperate with, endorse or support platforms that hand
out games, whatever they plan for the future, and does not help them
integrate its code. Problems with a build obtained from such a platform are
not supported.

## Reporting a violation

Open an [issue](https://github.com/PabloVSouza/typex2-recomp/issues) or write
in the [Discord server](https://discord.gg/bEQYMsEe9A) when the project's code
is shipped without its source, or its name or logo is used against this
policy. The maintainer first asks the people responsible to comply; if they
don't, the project sends takedown notices for the copies of its code
distributed against the license.
