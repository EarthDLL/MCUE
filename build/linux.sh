#!/bin/sh
printf '\033c\033]0;%s\a' MCUE2
base_path="$(dirname "$(realpath "$0")")"
"$base_path/linux" "$@"
