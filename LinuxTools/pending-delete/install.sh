#!/usr/bin/env bash
#
# 把 pending-delete 部署到本机（软链方式，源文件始终留在本目录，改这里即生效）
#
#   ./install.sh              部署：建软链 + 启用两个 timer
#   ./install.sh --uninstall  卸载：停掉 timer 并移除软链
#
set -euo pipefail

SRC=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)
BIN_DIR="${BIN_DIR:-$HOME/.local/bin}"
CONF_DIR="${CONF_DIR:-${XDG_CONFIG_HOME:-$HOME/.config}/pending-delete}"
UNIT_DIR="${UNIT_DIR:-${XDG_CONFIG_HOME:-$HOME/.config}/systemd/user}"

UNITS=(pending-delete-sweep.service pending-delete-sweep.timer
       pending-delete-purge.service pending-delete-purge.timer)
TIMERS=(pending-delete-sweep.timer pending-delete-purge.timer)

link() { # link <目标> <链接>
    local target=$1 link=$2
    mkdir -p -- "$(dirname -- "$link")"
    if [[ -L $link ]]; then
        local cur; cur=$(readlink -f -- "$link")
        [[ $cur == "$target" ]] && { echo "已存在: $link"; return 0; }
        rm -f -- "$link"
    elif [[ -e $link ]]; then
        echo "跳过（已存在且不是软链）: $link" >&2
        return 0
    fi
    ln -s -- "$target" "$link"
    echo "链接: $link -> $target"
}

sysd() { systemctl --user "$@" 2>/dev/null || echo "（跳过 systemctl --user $*：当前无用户会话）" >&2; }

deploy() {
    [[ -x $SRC/pending-delete ]] || { echo "找不到 $SRC/pending-delete" >&2; exit 1; }
    link "$SRC/pending-delete" "$BIN_DIR/pending-delete"
    link "$SRC/dirs.conf"      "$CONF_DIR/dirs.conf"
    local u
    for u in "${UNITS[@]}"; do link "$SRC/systemd/$u" "$UNIT_DIR/$u"; done

    sysd daemon-reload
    sysd enable --now "${TIMERS[@]}"
    echo
    echo "完成。常用命令："
    echo "  pending-delete -n sweep        # 预览会移走哪些文件"
    echo "  pending-delete status          # 查看待删除区"
    echo "  systemctl --user list-timers 'pending-delete-*'"
    echo "  journalctl --user -u pending-delete-sweep.service"
    echo
    echo "别忘了先编辑: $SRC/dirs.conf"
}

remove() {
    sysd disable --now "${TIMERS[@]}"
    rm -f -- "$BIN_DIR/pending-delete" "$CONF_DIR/dirs.conf"
    local u
    for u in "${UNITS[@]}"; do rm -f -- "$UNIT_DIR/$u"; done
    sysd daemon-reload
    echo "已卸载（待删除区里的数据没有动，在 ~/.local/share/pending-delete）"
}

case ${1-} in
    --uninstall|-u) remove ;;
    "")             deploy ;;
    *) echo "用法: $0 [--uninstall]" >&2; exit 1 ;;
esac
