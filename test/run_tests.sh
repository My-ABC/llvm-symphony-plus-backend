#!/usr/bin/env bash
# SymPl 后端测试运行器：对 test/codegen/*.ll 执行 llc-14 + FileCheck-14。
#
# 前置条件：
#   1. 已构建插件：build/lib/Target/SymPl/libLLVMSymPl.so
#   2. 已安装 llvm-14 工具链（llc-14、FileCheck-14）
#
# 用法：
#   ./test/run_tests.sh            # 使用默认路径
#   SYMPL_PLUGIN=/path/to/libLLVMSymPl.so ./test/run_tests.sh
#   LLC=llc-14 FileCheck=FileCheck ./test/run_tests.sh
set -uo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SO="${SYMPL_PLUGIN:-$ROOT/build/lib/Target/SymPl/libLLVMSymPl.so}"
LLC="${LLC:-llc-14}"
FILECHECK="${FileCheck:-${FILECHECK:-FileCheck-14}}"

if [[ ! -f "$SO" ]]; then
  echo "error: plugin not found: $SO" >&2
  echo "build it first: mkdir -p build && cd build && cmake -DLLVM_DIR=/usr/lib/llvm-14/cmake .. && make" >&2
  exit 1
fi

pass=0
fail=0
failed_tests=()

for f in "$ROOT"/test/codegen/*.ll; do
  if out="$("$LLC" -load="$SO" -march=symphonyplus -filetype=null \
             -print-after=finalize-isel "$f" 2>&1)" && \
     printf '%s\n' "$out" | "$FILECHECK" "$f"; then
    echo "PASS $(basename "$f")"
    pass=$((pass + 1))
  else
    echo "FAIL $(basename "$f")"
    fail=$((fail + 1))
    failed_tests+=("$f")
  fi
done

echo "----------------------------------------"
echo "$pass passed, $fail failed"
if (( fail > 0 )); then
  printf 'failed: %s\n' "${failed_tests[@]}"
  exit 1
fi
