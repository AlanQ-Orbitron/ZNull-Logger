#!/bin/bash

cd "$(dirname "$0")" || exit 1

CONFIG="project.conf"


if [[ ! -f "$CONFIG" ]]; then
cat > "$CONFIG" << EOF
NAME="$(basename "$PWD")"
BUILD_DIR="build"
BUILD_TYPE="Debug"
CXX_STANDARD=23
ENABLE_TESTS=ON
EOF
fi

source "$CONFIG"

setup() {
    for TYPE in Debug Release; do
        echo "Configuring $NAME ($TYPE)..."

        find . -type f -name ".gitkeep" -delete

        cmake -S . -B "$BUILD_DIR/$TYPE" \
            -DPROJECT_NAME="$NAME" \
            -DCXX_STANDARD="$CXX_STANDARD" \
            -DENABLE_TESTS="$ENABLE_TESTS" \
            -DCMAKE_BUILD_TYPE="$TYPE" || return 1
    done
    ln -sf "$BUILD_DIR/Debug/compile_commands.json" compile_commands.json
}

save_config() {
    cat > "$CONFIG" << EOF
NAME="$NAME"
BUILD_DIR="$BUILD_DIR"
BUILD_TYPE="$BUILD_TYPE"
CXX_STANDARD="$CXX_STANDARD"
ENABLE_TESTS="$ENABLE_TESTS"
EOF
}

conf_verifier() {
    local string="${1}"
    local -n var="${2}"
    shift 2
    if [[ -z "$@" ]]; then
        read -rp "${string} | ${var} |: " input
        echo "${input:-$var}"
        var="${input:-$var}"
        save_config
        return 0
    fi
    while true; do
        local input
        read -rp "${string} | ${var} |: " input
        if [[ -z "$input" ]]; then
            echo "${input:-$var}"
            var="${input:-$var}"
            save_config
            return 0
        fi
    for arg in "$@"; do
        if [[ "$input" == "$arg" ]]; then
            echo "$input"
            var="$input"
            save_config
            return 0
        fi
        echo "Invalid Inputs | ${@}"
    done done
}

configure() {
    conf_verifier "Project Name" NAME
    conf_verifier "Build Directory" BUILD_DIR
    conf_verifier "C++ Standard" CXX_STANDARD
    conf_verifier "Testing" ENABLE_TESTS ON OFF
}

build() {
    if [[ "${1}" != "Debug" && "${1}" != "Release" ]]; then
        echo "invalid build type: ${1}"
        return 1
    fi
    if [[ ! -d "${BUILD_DIR}/${1}" ]]; then
        mkdir -p "${BUILD_DIR}/${1}"
    fi
    cmake -S . -B "$BUILD_DIR/${1}" \
        -DPROJECT_NAME="$NAME" \
        -DCXX_STANDARD="$CXX_STANDARD" \
        -DENABLE_TESTS="$ENABLE_TESTS" \
        -DCMAKE_BUILD_TYPE="${1}" &&
    ln -sf "$BUILD_DIR/${1}/compile_commands.json" compile_commands.json &&
    cmake --build "$BUILD_DIR/${1}" -j"$(nproc)"
}

run() {
    if [[ -x "${BUILD_DIR}/${1}/${NAME}" ]]; then
        "${BUILD_DIR}/${1}/${NAME}"
    else
        echo "Missing Execution | build"
        return 1
    fi
}

clean() {
    if [[ "${1}" != "Debug" && "${1}" != "Release" ]]; then
        echo "invalid build type: ${1}"
        return 1
    fi
    cmake --build "${BUILD_DIR}/${1}" --target clean
}

case "${1:-help}" in
    setup)
        setup
        ;;
    configure|config|conf)
        configure
        ;;
    build)
        build "${2:-$BUILD_TYPE}"
        ;;
    run)
        run "${2:-$BUILD_TYPE}"
        ;;
    clean)
        clean "${2:-$BUILD_TYPE}"
        ;;
    help|--help|-h)
        echo "The Setup File For CMAKE | By Zatter"
        echo ""
        echo "./<project>.sh [OPTIONS] [ARGUMENTS] [FLAGS]"
        echo ""
        echo "setup                              | makes your home dir your project-name"
        echo "configure, config, conf            | change configuration of project.conf"
        echo "build                              | compiles with cmake"
        echo "run                                | runs with terminal"
        echo "clean                              | cleans build directoy"
        echo "help, --help, -h                   | for more information"
        echo ""
        echo "Thank you for using my template! https://github.com/AlanQ-Orbitron/Zatters-CMake-Template"
        ;;
    *)
        echo "Missing Command: $1"
        echo "Try './<project>.sh --help' for more information."
        exit 1
        ;;
esac

case "$2" in
    -f)
        echo "force"
        ;;
    *)
        ;;
esac

