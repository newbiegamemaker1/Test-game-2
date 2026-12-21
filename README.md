# WASTELAND — Outskirts

A mobile-first, low-poly third-person survival game prototype built with Three.js. The project is currently delivered as a browser game and can be tested on Android in a modern browser.

## Play
https://newbiegamemaker1.github.io/Test-game-2/

The game loads Three.js from jsDelivr, so an internet connection is required.

## Current gameplay
- Third-person follow camera and low-poly player character
- Procedurally placed ruined buildings, dead trees, rocks and supply crates
- Touchscreen movement stick, camera drag and sprint controls
- Keyboard movement with WASD or arrow keys
- Pause menu, restart flow and survivor pack inventory
- Consumable canned food and bottled water, plus scrap-based field medkit crafting
- Hostile creatures that pursue and damage the player
- Close-range melee attack with enemy health and kill tracking
- Health, water and hunger survival meters
- Scavenging crates for water, food and scrap
- A tracked outpost objective: secure three caches and eliminate two hostiles for a scrap reward
- Automatic local save, manual save and resume after reopening the game

## Controls
- Left virtual stick: move
- Drag the world: rotate the camera
- Sprint: hold the sprint button
- Attack: hit nearby enemies
- Scavenge: collect a nearby supply crate
- Save: manually save the current run
- Keyboard: WASD/arrow keys move, Space attacks, E scavenges, I opens the pack, Escape pauses, Shift sprints
- Pack: use food and water; craft and immediately use a field medkit for 3 scrap
- Pause menu: resume, save now or restart the run

## Development roadmap
1. Stabilize the survival loop, controls, inventory and save/death handling
2. Split the monolithic prototype into maintainable gameplay modules
3. Add equipment slots, weapon variety, tools and deeper crafting/building
4. Add enemy archetypes, navigation, hit reactions and balanced combat
5. Expand the world with landmarks, interiors, quests and progression
6. Add audio, animation, settings, accessibility and performance profiles
7. Run browser/device testing and package a signed Android build

This is an active prototype, not a finished or release-ready indie game. Automated repository checks run before GitHub Pages deployment. These checks validate the page structure, core gameplay hooks and JavaScript module syntax; they do not replace hands-on browser or Android device testing. The project is still a prototype and does not yet produce an installable Android APK.
