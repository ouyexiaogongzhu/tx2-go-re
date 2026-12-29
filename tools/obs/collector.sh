#!/usr/bin/env bash
# T10 deliverable: OTLP collector (Jaeger all-in-one) start script.
#
# 235 集群紀律 (OBS 3.2.2): starting a STOPPED collector is this script's job;
# a RUNNING collector is never touched (no restart, no stop) — restarts need
# Manager authorization. usage: tools/obs/collector.sh
set -euo pipefail

C=tianxia2-jaeger
state=$(docker inspect -f '{{.State.Running}}' "$C" 2>/dev/null || echo absent)
case "$state" in
  true)
    echo "collector=$C state=running otlp=4317 ui=16686 (untouched)"
    ;;
  false)
    docker start "$C" >/dev/null
    echo "collector=$C state=started otlp=4317 ui=16686"
    ;;
  absent)
    echo "collector=$C absent — create it first ( Manager-authorized provisioning), refusing" >&2
    exit 1
    ;;
esac
