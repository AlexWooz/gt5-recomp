# Prints the processor level the game code is built for on this PC (GT5_CPU in GT5\CMakeLists.txt):
#   avx2      AVX2, FMA, BMI1, BMI2, MOVBE, LZCNT, POPCNT: Intel 2013 (Haswell) and later Core, AMD 2015 and later
#   avx-fma   AVX and FMA without AVX2: AMD FX Piledriver / Steamroller
#   avx       AVX without FMA: Intel 2nd / 3rd generation Core (Sandy / Ivy Bridge), AMD FX Bulldozer
#   sse42     SSE4.2 and POPCNT without AVX: Intel Pentium / Celeron before 2020, Atom, 1st generation Core
#   old       none of these (no SSE4.2): the game can't run here
# It asks the compiler that builds the game (clang-cl -march=native lists what this processor and this Windows
# both support), so nothing is downloaded and no code of its own is run. Without a compiler it asks Windows,
# which can't tell FMA: AVX then means avx. Called by build.cmd and setup.ps1; writes nothing but a temporary
# empty file.
#   powershell -NoProfile -ExecutionPolicy Bypass -File cpu_level.ps1 [<clang-cl.exe>] [-Detail] [-March <cpu>]
# -March (testing): the answer for another processor than this one (sandybridge, bdver2, nehalem, ...).
param([string]$ClangCl = "", [switch]$Detail, [string]$March = "native")
$f = @{}
if ($ClangCl -and (Test-Path -LiteralPath $ClangCl)) {
    $tmp = Join-Path ([IO.Path]::GetTempPath()) "gt5_cpu_level_$PID.c"
    try {
        [IO.File]::WriteAllText($tmp, "`n")
        $out = & $ClangCl /nologo "/clang:-march=$March" /clang:-dM /E $tmp 2>$null
        foreach ($l in $out) { if ("$l" -match '^#define __([A-Z0-9_]+)__ 1$') { $f[$Matches[1]] = $true } }
    } catch { }
    finally { Remove-Item -LiteralPath $tmp -ErrorAction SilentlyContinue }
}
$how = "the compiler"
if (-not $f.ContainsKey("SSE2")) {
    # No compiler (or it said nothing): Windows. 38/39/40 = SSE4.2 / AVX / AVX2 available; AVX also needs the
    # system to keep its registers (enabled XState feature 2). A Windows too old to know 38-40 answers no to all.
    $how = "Windows"
    $f = @{}
    try {
        if (-not ("Gt5Pc.CpuLevel" -as [type])) {
            Add-Type -Namespace Gt5Pc -Name CpuLevel -MemberDefinition @'
[DllImport("kernel32.dll")] public static extern bool IsProcessorFeaturePresent(uint feature);
[DllImport("kernel32.dll")] public static extern ulong GetEnabledXStateFeatures();
'@
        }
        $avxState = ([Gt5Pc.CpuLevel]::GetEnabledXStateFeatures() -band 4) -ne 0
        if ($avxState -and [Gt5Pc.CpuLevel]::IsProcessorFeaturePresent(40)) {
            foreach ($k in "AVX2", "AVX", "FMA", "BMI", "BMI2", "MOVBE", "LZCNT", "POPCNT", "SSE4_2") { $f[$k] = $true }
        } elseif ($avxState) {
            foreach ($k in "AVX", "POPCNT", "SSE4_2") { $f[$k] = $true }    # every AVX processor has SSE4.2 and POPCNT
        } elseif ([Gt5Pc.CpuLevel]::IsProcessorFeaturePresent(38)) {
            foreach ($k in "POPCNT", "SSE4_2") { $f[$k] = $true }           # every SSE4.2 processor has POPCNT
        }
    } catch { }
}
$level = if ($f.AVX2 -and $f.FMA -and $f.BMI -and $f.BMI2 -and $f.MOVBE -and $f.LZCNT -and $f.POPCNT) { "avx2" }
         elseif ($f.AVX -and $f.FMA -and $f.POPCNT) { "avx-fma" }
         elseif ($f.AVX -and $f.POPCNT) { "avx" }
         elseif ($f.SSE4_2 -and $f.POPCNT) { "sse42" }
         else { "old" }
if ($Detail) {
    $has = @("SSE4_2", "POPCNT", "AVX", "FMA", "AVX2", "BMI", "BMI2", "MOVBE", "LZCNT", "F16C", "AVX512F") | Where-Object { $f[$_] }
    Write-Output "$level (from $how; $($has -join ' '))"
} else {
    Write-Output $level
}
