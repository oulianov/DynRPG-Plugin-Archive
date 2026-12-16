# DynRPG Plugin Archive

Plugins for [DynRPG](https://rewking.com/dynrpg/), the plugin SDK for RPG Maker 2003, that are
not archived in [rewrking/DynRPG-plugin-archive](https://github.com/rewrking/DynRPG-plugin-archive)
or [CortiWins/CortiPluginCollection](https://github.com/CortiWins/CortiPluginCollection).

They are kept here so that games, and the test game of EasyRPG Player, can link to them.

## Plugins

| Plugin | Version | Author | Folder | Source |
| --- | --- | --- | --- | --- |
| Dynamic Text Plugin (DynText) | 1.10 | Kazesui | [dyntext](dyntext) | no |
| DynParams | 1.2.2.1 | Aubrey the Bard (Bernard J. Badger) | [dynparams](dynparams) | yes |
| Main Menu Game Playtime Clock | 4.1 | PepsiOtaku | [game_clock](game_clock) | yes |
| CMS Tools: Advanced Faster ATB | 2.0 | PepsiOtaku | [faster_atb_advanced](faster_atb_advanced) | yes |
| Pathfinding Plugin (Pathfinder) | not stated (2012) | anti-freak | [pathfinder](pathfinder) | yes |
| Kaze Line of Sight Plugin (KazeLoS) | 1.01 | Kazesui | [kazelos](kazelos) | no |
| Particle Effects Plugin (V1) | not stated (2012) | Kazesui | [particle_effects_v1](particle_effects_v1) | yes |
| Particle Effects Plugin V2 (KazeParticles) | 2.01 | Kazesui | [particle_effects_v2](particle_effects_v2) | yes |
| DynDataAccess (documentation only) | 1.2 | Aubrey the Bard, DJC, xshobux | [dyndataaccess](dyndataaccess) | [in its repository](https://github.com/AubreyTheBard/DynDataAccess) |

## Layout

Each folder holds:

- the plugin DLL, under its original file name;
- the original readme or documentation;
- `DynRPG.ini`, when the release has settings for it;
- images the plugin needs at run time (`Picture/`, or beside the DLL);
- `src/`, the source code, when the release has it;
- `release/`, the original release archive, unchanged. It also holds the demo project.

Notes:

- `dynparams/DynRPG.ini` is the file of the demo project. Only its `[DynParams]` section
  belongs to the plugin.
- The readme of `faster_atb_advanced` is `faster_atb_advanced_template.txt`.
- `particle_effects_v1` needs `Particle.PNG` in the `DynPlugins` folder of the game, beside
  `ParticleEffects.dll`: it is the default image of the particles.
- The source code of both particle plugins was released apart from the plugins. The header of
  `particle_effects_v2/src/main.cpp` says version 2.00 and `stream.cpp` is newer than the DLL
  (2.01), so the source may not match the DLL exactly.
- `pathfinder/readme.txt` is in German and English, encoded in ISO-8859-1.
- `dyndataaccess` only holds the documentation and the license (MIT) of DynDataAccess. The DLL
  and the source code are in [its own repository](https://github.com/AubreyTheBard/DynDataAccess).

## Rights

All rights stay with the authors of the plugins. Nothing here is relicensed. If you are the
author of a plugin and want it removed, open an issue and it will be taken down.

## Other archives

- [rewrking/DynRPG-plugin-archive](https://github.com/rewrking/DynRPG-plugin-archive):
  PepsiOtaku's plugins and others.
- [CortiWins/CortiPluginCollection](https://github.com/CortiWins/CortiPluginCollection):
  Corti's plugins.
- [AubreyTheBard/DynDataAccess](https://github.com/AubreyTheBard/DynDataAccess): DynDataAccess,
  in its own repository.
