# What picoos can do by plain words
One typed sentence -> one action (or several, for "do this and then that"). picoos is a small text computer (files, web, music, clock).

| action | meaning | command line it becomes |
|---|---|---|
| list_files | which files are here / in a folder | `ls` or `ls DIR` |
| go_folder | go into a folder, back/up, or home | `cd DIR`, `cd ..`, `cd` |
| where_folder | which folder am I in | `pwd` |
| read_file | show what a file says | `cat FILE` |
| edit_file | open a file to change it, write a new file | `edit FILE` |
| copy_file | copy / back up a file | `cp FILE NEW` |
| rename_file | rename or move a file | `mv FILE NEW` |
| delete_file | delete a file or folder | `rm FILE` |
| make_folder | new folder | `mkdir NAME` (spaces become -) |
| find_text | search inside own files and notes | `find WORDS` |
| add_note | write something down, remember something | `note TEXT` |
| open_notes | see or open my notes | `note` |
| clear_screen | empty the screen | `clear` |
| memory | how much RAM is used | `mem` |
| help | what can I do, how does a command work | `help` or `help COMMAND` |
| list_apps | which programs are installed | `apps` |
| wifi_state | am I online, my IP address, which network | `wifi` |
| wifi_join | connect to a network | `wifi NAME`, or `wifi` with no name |
| wifi_off | disconnect, forget the network | `wifi off` |
| keyboard_connect | connect the Bluetooth keyboard, is it connected | `bt` |
| keyboard_pair | pair a new / another keyboard | `bt pair` |
| keyboard_forget | forget the keyboard | `bt off` |
| sound_connect | connect / pair headphones, earbuds, a speaker | `bt sound` |
| sound_forget | forget or disconnect the headphones | `bt sound off` |
| ping | does a computer or site answer | `ping HOST` |
| video | find or play a video on YouTube | `yt WORDS` |
| music | play or find a song, artist, genre, album, playlist | `music WORDS`, `music album WORDS`, `music artist WORDS`, `music playlist WORDS` |
| pictures | look at pictures / photos of something from the internet | `pins WORDS` |
| play_again | the last thing played, once more | the last `yt`/`music`/`pins` line |
| ssh | log in to another computer | `ssh NAME@HOST` |
| telegram | read my Telegram chats, open a chat with someone | `tg` or `tg PERSON` |
| date | what time is it, what day is it | `date` |
| set_timezone | change the time zone | `tz +2` |
| timer | count down, remind me in N minutes | `timer 10m`, `timer 1h30m TEXT` |
| alarm | wake me / remind me at a time | `alarm 7:30 TEXT`, `alarm 7:30 daily TEXT` |
| list_alarms | which alarms and timers are set | `alarm` |
| stop_timer | cancel / remove the timer | `alarm rm N` |
| stop_alarm | cancel / remove the alarm | `alarm rm N` |
| calendar | show the month and what is planned | `cal` |
| add_event | put something with a date in the calendar | `cal add 2026-12-31 20:00 TEXT` |
| stopwatch | measure how long something takes | `stopwatch` |
| brighter / darker / set_brightness | the screen's light | `brightness N` (5-100) |
| calc | a sum | `calc 12*9` |
| open_site | open a web page | `web ADDRESS` |
| web_search | search the internet; a question about the world | `search WORDS` |
| download | save a file from the internet | `get ADDRESS` |
| share | send files between this computer and a phone | `share` or `share FILE` |
| update | install a newer picoos | `update` |
| read_mail | is there new mail, list the inbox | `mail` |
| open_mail | read one mail | `mail 1` (1 = newest) |
| write_mail | write / send a mail | `mail new` or `mail new ADDRESS` |
| reply_mail | answer a mail | `mail reply 1` |
| run_program | run a program file | `run FILE` |
| repeat | do the last command again | the last command line |
| none | not an order for this computer: small talk, feelings, lights/doors/cars/phone calls, writing poems, buying | nothing |
