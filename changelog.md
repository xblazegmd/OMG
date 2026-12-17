# OMG!
## v1.6.0
- Add individual level settings
- Add "Start %" setting, allowing you to change the percentage in which the reaction plays

## v1.5.0
- Update to Geode v6
- Add __Wpopoff's__ completion of [Grief](https://www.youtube.com/watch?v=5SV7VnDdUTk)
- Add __Zoink's__ completion of [Grief](https://www.youtube.com/live/u9VhabpSs44?t=5362)
- Add __Zoink's__ completion of [Artemis 13](https://www.youtube.com/watch?v=FgjOM0ef1N8)
- Add __Wpopoff's__ completion of [Society](https://www.youtube.com/watch?v=H1KvNOL5aeI)
- Add __Diamond's__ completion of [Azure Flare](https://www.youtube.com/watch?v=r6hQ5Se2i8U)
- Add __Trick's__ completion of [Firework](https://www.youtube.com/watch?v=QBe5x2o9v2w)
- Add __Polterghast's__ completion of [Apocalyptic Trilogy](https://www.youtube.com/watch?v=RUBbpsTR5eU)
- Add __Vortrox's__ completion of [Cycles X](https://www.youtube.com/watch?v=Cq1ysv-7-w0)
- Add __Vortrox's__ completion of [Erebus](https://www.youtube.com/watch?v=kpmMBNufgS4)
- Add __Kingsammelot's__ completion of [Omicron](https://www.youtube.com/watch?v=yw_GbZq7fMo)
- Switch to using `asp::fs` for file operations instead of `std::filesystem` <c-a6a6a6>(mainly because v6 now uses `asp::fs`)</c>
- Change default volume to 50
- Optimize the mods code

## 1.4.5
- List *Doggie's completion of Grief* on about.md

## 1.4.4
- Add __Doggie's__ completion of [Grief](https://www.twitch.tv/doggie/clip/AliveCreativePuppyDatSheffy-2pH0LW9rnFllfF4i)

## 1.4.3
- Fix *Cuatrocientos' completion of Flamewall* not working

## 1.4.2
- Add __Wpopoff's__ completion of [Thinking Space II](https://www.youtube.com/watch?v=hJHiGeuahTI) (a swing and a mi-)
- Add __Zoink's__ completion of [Zodiac](https://www.youtube.com/watch?v=v1Gj1iRg3cY)
- Add __RaeveZ's__ completion of [Slaughterhouse](https://youtu.be/XOzY7Vs2xgA?si=IxB5pCtu4uDbvXUi) (VAMOS COLOMBIA)
- Make it so you can't toggle *"No Reaction on Normal Mode"* if *"No Reaction on Practice Mode"* and *"No Reaction on Startpos"* are on (at that point just turn off the mod ToT)

## 1.4.1
- *As seen on YouTube!*
- Add uncensored version of *Zoink's completion of [Boobawamba](https://www.youtube.com/watch?v=DXV7CVkos7I)* <c-a6a6a6>(tysm denkyuzu)</c>
- BUT IS IT POSSIBLE WITH ACCURATE HITBOXES???????

## 1.4.0
- Add __Vortrox's__ completion of [Time Extreme](https://www.youtube.com/watch?v=EOfp_nv11Rg)
- Add __Vortrox's__ completion of [Yatagarasu](https://www.youtube.com/watch?v=-T10YVjL-Yk)
- Add __Zoink's__ completion of [Boobawamba](https://www.youtube.com/watch?v=DXV7CVkos7I)
    - *<c-a6a6a6>no uncensored version cuz I just couldn't find a way to download that, sry</c>*
- Switch to using `FMODAudioEngine::playEffectAdvanced` instead of using raw FMOD for playing reactions
- Remove preloading setting <c-a6a6a6>(should not be needed anymore thanks to the changes above!)</c>
- Made *totalgd's completion of Unnerfed Sakupen Circles* quieter

## 1.3.4
- Fix memory leaks

## 1.3.3
- Add __totalgd's__ completion of [Unnerfed Sakupen Circles](https://youtu.be/TY3DB4M8tgA)
- Update mod logo
- Optimize preloading
- Add Patreon links

## 1.3.2
- Add __Zoink's__ completion of [Tidal Wave](https://www.youtube.com/watch?v=9fsZ014qB3s)
- Add __Zoink's__ completion of [Acheron](https://youtu.be/sBKR6aUorzA)
- Fix audio not playing when setting reaction to *"Thinking Space II (Zoink)"*

## 1.3.1
- Bug fixes (didn't exit properly if a `Result` returned Err ;-;)
- Use .ogg instead of .mp3
- Nothing else tbh *look at the changes below for interesting stuff*

## 1.3.0
- April Fools is over :(
- Add __Kingsammelot's__ completion of [Killbot](https://youtu.be/I1_yfoHOrbQ)
- Add Custom Reactions
- Add option to preload sounds (this should hopefully fix any lag issues)
- Add option to disable the reactions on platformer
- Lots of internal refactors
- Use `playPlatformerEndAnimationToPos` instead of `levelComplete` for playing the reactions with end triggers

## 1.2.1
- wat

## 1.2.0
- Add __Zoink's__ completion of [Orbit](https://youtu.be/QKcv8DkNPd0?si=OJdK0ou-j5u4SI0g)
- Add __Kingsammelot's__ completion of [Artificial Ascent](https://www.youtube.com/watch?v=q8f7yzvM8EQ)
- Add __Npesta's__ completion of [Deimos (EndLevel)](https://www.youtube.com/watch?v=FgxsNzQnF5o)
- Add __AeonAir's__ completion of [Tartarus](https://www.youtube.com/watch?v=areGj_ppaYo)
- Add __Npesta's__ completion of [WOW](https://www.youtube.com/watch?v=CbUVw7p0Ebg)
- Add ability to use a specific reaction instead of a random one
- Normalized reaction volume and made them louder (plz turn down your volume)
- Fix reactions not working with end triggers

## 1.1.0
- Add __nebnoob's__ verification of [Unnerfed Zodiac](https://youtu.be/3mvddPaNklg)

## 1.0.0
- The smallest update ever. It only adds, idk, the whole mod? Yeah very small ik
