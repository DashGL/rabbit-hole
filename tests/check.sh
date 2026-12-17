#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy
for file in public/learn/*.c; do
    game=$(basename "$file" .c)
    echo "Testing $game"
    # shellcheck disable=SC2046
    ${CC:-cc} -std=c11 -Wall -Wextra -Werror -Ipublic/learn \
        -DLESSON="\"$game.c\"" -D"$game" tests/lesson.c \
        $(sdl2-config --cflags --libs) -lm -o "$tmp/test"
    "$tmp/test"
done
