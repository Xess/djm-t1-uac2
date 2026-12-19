#!/bin/bash
# usage: run.sh main|emergency Script.java args...
export JAVA_HOME=/usr/lib/jvm/java-25-openjdk-amd64
cd /workspace/djm-t1/ghidra
v=$1; shift; s=$1; shift
/opt/ghidra/current/support/analyzeHeadless project djmt1 -process djmt1_v300_$v.bin -noanalysis -scriptPath scripts -postScript $s "$@" 2>&1 | grep -E "ERROR|Exception" | head -5
