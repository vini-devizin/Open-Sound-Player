# Open Sound Player

![Static Badge](https://img.shields.io/badge/Language-C-blue) ![Static Badge](https://img.shields.io/badge/Audio-Miniaudio-green)

An open-source music player written in C

## Powered by Miniaudio

Miniaudio is a lightweight audio playback and capture library written in C. It handles the audio in OSP

## Features

- Music reproduction
- Library navigation
- Reproduction control

## Dependencies

- `Miniaudio.h`(Included in repository): [https://github.com/mackron/miniaudio](https://github.com/mackron/miniaudio)
- `Ncurses`: [https://github.com/mirror/ncurses](https://github.com/mirror/ncurses)

## Installation

Download `osp-linux-x86_64` or compile the source code with:

```bash
git clone https://github.com/vini-devizin/Open-Sound-Player.git
cd Open-Sound-Player
gcc src/* -Wall -Wextra -Wpedantic -Iinclude -lm -lpthread -lncurses -o osp
```

## Utilization

OSP needs a folder named "Music", with mp3 files inside

## License

[GNU General Public License v3.0](https://github.com/vini-devizin/Open-Sound-Player/blob/main/LICENSE)

