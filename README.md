# seraph

C++ unlock all for Rec Room. Clothes, skins and 100 packs of each consumable. no http hooks.

Made for build `20230526`.

![how it works: ](assets/how-it-works.png)

In the picture, 
solid boxes = mod.
dashed boxes = rec room.

## unlocks

- **clothes:** every item in every combination
- **skins:** every tool skin, except the rally buggys
- **consumables:** 100 packs of each, plus hair dyes and head potions

## use

1. open `seraph.sln` in visual studio 2022/2026 and build `Release | x64`.
2. start rec room.
3. load `bin\Release\seraph.dll` with any DLL loader.

It only changes the game mem. no menu. load it again after every restart.

## Good to know

- im NOT responsible for bans if servers start patching against this ;)
- server could still refuse a consumable
- A game update can break it so check ur 