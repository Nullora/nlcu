# NLCU
AutoAccept for league. 
# Usage
Just install and unzip the latest release and open nlcu.exe and let it do its thing. 
# Features
- Variable refresh timers, depending on current client state (in lobby = 1 seconds, in game = 5 seconds, champselect = 2 seconds..)
- If in queue, nlcu checks for the `ready check` every 10 milliseconds to ensure instant accept. It then goes back to slow refresh timers to keep low load on the cpu.
- After an accept, the league client is `force minimized` if you are doing something else on your computer and dont want league popping up. theres no way to stop the popup, the only thing you can do is instantly minimize it, so you still see a flicker.

# Potential updates
- i might add a gui but its really not needed. its literally a script that runs in the background it doesnt need a gui unless i plan on expanding massively.
- might add an auto updater so you simply run `nlcu update` and it checks its current version and the latest version and act accordingly.
