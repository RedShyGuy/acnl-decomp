# Disable the decompiler-based auto analyzers for a headless import of large binaries
#
# @runtime Jython
# @category ACNL

opts = getCurrentAnalysisOptionsAndValues(currentProgram)
for k in sorted(opts):
    if k.startswith('Decompiler') and '.' not in k:
        print('disabling %s (was %s)' % (k, opts[k]))
        setAnalysisOption(currentProgram, k, 'false')
