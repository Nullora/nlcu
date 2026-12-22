# NLCU
AutoAccept for league. 

# Features
- Variable refresh timers, depending on current client state (in lobby = 1 seconds, in game = 5 seconds, champselect = 2 seconds..)
- If in queue, nlcu checks for the `ready check` every 10 milliseconds to ensure instant accept. It then goes back to slow refresh timers to keep low load on the cpu.
- After an accept, the league client is `force minimized` if you are doing something else on your computer and dont want league popping up. theres no way to stop the popup, the only thing you can do is instantly minimize it, so you still see a flicker.
- Full functionality with the mobile app `ntfy`. NLCU can send you notifications of the current client state.

# Usage
## Core (No notifications / modification)
- Install and unzip the latest release.
- Run nlcu.exe and thats it.
## Full (Notifications + future modification)
- Add the unzipped folder to path. [tutorial](https://windowsloop.com/how-to-add-to-windows-path/).
- From a fresh command shell, run `nlcu ntfylobby {topic_name}` to add your ntfy topic.
- Then run `nlcu ntfy`. If the topic name was correct, you will enable notifications.
- Run `nlcu` if you dont want notifications.

# Potential updates
- i might add a gui but its really not needed. its literally a script that runs in the background it doesnt need a gui unless i plan on expanding massively.
- might add an auto updater so you simply run `nlcu update` and it checks its current version and the latest version and act accordingly.
