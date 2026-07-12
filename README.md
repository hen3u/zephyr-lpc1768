# zephyr-lpc1768

The purpose of this repository is to learn building Zephyr out-of-tree application
for an lpc1768 based board (neither soc nor board is supported in upstream Zephyr).

## Install
```bash
sudo apt install -y python3-venv
git clone git@github.com:hen3u/zephyr-lpc1768.git zephyr-project
cd zephyr-project
python3 -m venv .venv
source .venv/bin/activate
pip install west
cd my-app
west init -l .
west update
pip install -r ../zephyr/scripts/requirements.txt # zephyr compilation dependencies
```

## Build
```bash
west build -t clean
west build -p always -b mbed_lpc1768 app -DBOARD_ROOT=$(pwd) -DSOC_ROOT=$(pwd) -DDTS_ROOT=$(pwd)
# Build result located in : build/zephyr/zephyr.bin
```

## Debug
```bash
# To print all files and content
find . -type f -not -path "./.venv/*" -not -path "./build/*" -print -exec cat {} \;
```