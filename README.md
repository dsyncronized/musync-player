# musync-p/ayer
musync-p/ayer is a pendant-shaped mp3 player made with the ESP32

## Run
* `git clone https://github.com/dsyncronized/musync-player`
* `pio project init --ide [your IDE here] -e esp32dev`

## OLED and encoder emulator
```sh
pio run -e esp32dev_emulator -t upload
python3 -m venv tools/.venv
tools/.venv/bin/python -m pip install -r tools/requirements.txt
tools/.venv/bin/python tools/oled_encoder_emulator.py --port /dev/ttyUSB0
```

use the serial device shown by your system (for example `dev/ttyUSB0` on linux). If
`--port` is omitted, the script lists available ports. The emulator build skips
physical rotary GPIO and streams each OLED frame over serial. the normal
`esp32dev` build keeps using the SSD1306 and hardware encoder

scroll the mouse wheel or use arrow keys to rotate. click the drawn knob or
press enter/space for a short press. `L`, `D`, and `T` send long, double, and
triple press events
