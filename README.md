# NLCU
AutoAccept for league. 
# Usage
Just install and unzip the latest release and open nlcu.exe and let it do its thing. 
# Features
- Variable refresh timers, depending on current client state (in lobby = 1 seconds, in game = 5 seconds, champselect = 2 seconds..)
- If in queue, nlcu checks for the `ready check` every 10 milliseconds to ensure instant accept. It then goes back to slow refresh timers to keep low load on the cpu.
- After an accept, the league client is `force minimized` incase you are doing something else on your computer and dont want league popping up. theres no way to stop the popup, the only thing you can do is instantly minimize it, so you still see a flicker.
- nlcu keeps track of how many games you played with it enabled, not that crazy of a feature just an extra number lol
-
# Note
- I probs wont update this until i personally want new functionality. if you find some niche edge case dont depend on me to fix it unless i dont have to go to absurd measures to recreate the bug. i made the thing so i dont have to accept, not to fix stupid edge cases

# Potential updates to come
- I might add a gui, but itll be fully ai generated and rendered on the gpu, no electron bs. Im making it w ai cz idk a single thing abt gui and would rather not learn anything abt it, i love my cli more than ever :3
- Variable minimizing. if the league client was focused then dont minimize on accept, if it wasnt (youre doing smth else on pc) then minimize instantly.
- Better state checking. make it so the program fully sleeps through the game instead of checking every 5 seconds. (idk how id make it detect that the game ended without checking every few seconds, so basically a stupid loophole)
- this project will either never be updated again or ill obsess over it for 2 weeks then never touch league again (hopefully, its hell.)
