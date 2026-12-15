#!/usr/bin/env bash
# One command: flash the STM32H5 sketch, build the ROS 2 package, launch the Linux side.
#
#   ./run.sh                 flash MCU + build + launch
#   ./run.sh --skip-flash    reuse the sketch already on the MCU
#   ./run.sh --skip-build    skip colcon build
#   DELAY=5.0 ./run.sh       seconds between arduino_proxy and stm_sub start
#   ROS_SETUP=/opt/ros/<distro>/setup.bash ./run.sh
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROS_SETUP="${ROS_SETUP:-/opt/ros/lyrical/setup.bash}"
DELAY="${DELAY:-2.0}"
FLASH=1
BUILD=1

for arg in "$@"; do
  case "$arg" in
    --skip-flash) FLASH=0 ;;
    --skip-build) BUILD=0 ;;
    -h|--help) sed -n '2,9p' "$0"; exit 0 ;;
    *) echo "unknown option: $arg" >&2; exit 2 ;;
  esac
done

# ---- 1. MCU: compile + upload (sketch starts running after upload) ----
if [ "$FLASH" -eq 1 ]; then
  LIB="$HERE/q_ros_str/libs/Arduino_RouterBridge_ROS"
  if [ ! -d "$LIB" ]; then
    echo ">> cloning Arduino_RouterBridge_ROS into q_ros_str/libs"
    git clone https://github.com/arduino-libraries/Arduino_RouterBridge_ROS "$LIB"
  fi
  echo ">> compiling and uploading sketch"
  ( cd "$HERE/q_ros_str/sketch" \
    && arduino-cli compile --profile default . \
    && arduino-cli upload  --profile default . )
fi

SOCK=/var/run/arduino-router.sock
if [ -S "$SOCK" ] && [ ! -w "$SOCK" ]; then
  echo "!! no permission on $SOCK. Run once: sudo usermod -aG arduino-router $USER" >&2
  echo "!! then log out and back in (or reconnect VS Code Remote-SSH)." >&2
fi
if ! systemctl is-active --quiet arduino-router 2>/dev/null; then
  echo "!! arduino-router.service is not active; the MCU topics will not appear" >&2
fi

# ---- 2. MPU: ROS 2 environment, proxy package, build, launch ----
# ROS setup scripts reference unset variables, so relax -u while sourcing
set +u
# shellcheck disable=SC1090
source "$ROS_SETUP"
set -u

# arduino_proxy lives in the arduino_router_ros package (not part of ROS 2 itself).
# Use a copy that is already built and sourced in your environment (for example in
# ~/ros_ws); only if none is found, clone a private copy into this project.
PKGS="ventuno_str_demo"
if ros2 pkg prefix arduino_router_ros >/dev/null 2>&1; then
  echo ">> using installed arduino_router_ros: $(ros2 pkg prefix arduino_router_ros)"
else
  PROXY_SRC="$HERE/ros_ws/src/arduino_router_ros"
  if [ ! -d "$PROXY_SRC" ]; then
    echo ">> arduino_router_ros not found; cloning a private copy into ros_ws/src"
    git clone https://github.com/arduino/arduino_router_ros.git "$PROXY_SRC"
  fi
  PKGS="arduino_router_ros ventuno_str_demo"
fi
if ! python3 -c "import msgpack, watchdog, numpy; from arduino.router_bridge import Bridge" 2>/dev/null; then
  echo ">> installing Python deps for arduino_proxy"
  pip install --break-system-packages msgpack watchdog numpy arduino-router-bridge
fi

# An old arduino_router_ros (before QoS support) rejects every topic registration
# from the MCU library, so nothing is ever published. Warn early.
PROXY_PY="$(python3 -c 'import arduino_router_ros.arduino_proxy as m; print(m.__file__)' 2>/dev/null || true)"
if [ -n "$PROXY_PY" ] && ! grep -q "qos_map" "$PROXY_PY"; then
  echo "!! installed arduino_router_ros looks too old (no qos_map in register_topic)." >&2
  echo "!! update it: git -C <its src folder> pull, then colcon build --packages-select arduino_router_ros" >&2
fi

if [ "$BUILD" -eq 1 ]; then
  echo ">> colcon build ($PKGS)"
  ( cd "$HERE/ros_ws" && colcon build --packages-select $PKGS --symlink-install )
fi
set +u
# shellcheck disable=SC1091
source "$HERE/ros_ws/install/setup.bash"
set -u

echo ">> launching (arduino_proxy, then stm_sub after ${DELAY}s); Ctrl-C to stop"
exec ros2 launch ventuno_str_demo bridge.launch.py "delay:=${DELAY}"
