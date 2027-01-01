# @runtime Jython
from ghidra.app.decompiler import DecompInterface
args = list(getScriptArgs())
addr = toAddr(int(args[0], 16))
f = getFunctionAt(addr)
print("function:", f)
if f is not None:
    d = DecompInterface()
    d.openProgram(currentProgram)
    res = d.decompileFunction(f, 120, monitor)
    print("completed:", res.decompileCompleted())
    if res.decompileCompleted():
        code = res.getDecompiledFunction().getC()
        print(code[:1500])
    else:
        print("error:", res.getErrorMessage())
