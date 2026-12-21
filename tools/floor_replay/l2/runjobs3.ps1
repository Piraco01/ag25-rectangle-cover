# Main session: run complete.exe jobs one after another at BelowNormal priority.
# Each line of the job file: <out file> <stdin file or -> <args...>
param([string]$JobFile)
Set-Location $PSScriptRoot
foreach ($line in Get-Content $JobFile) {
  if (-not $line.Trim()) { continue }
  $parts = $line.Split(' ')
  $out = $parts[0]; $in = $parts[1]; $args2 = $parts[2..($parts.Length - 1)]
  $t0 = Get-Date
  $sp = @{ FilePath = '.\complete3.exe'; ArgumentList = $args2; RedirectStandardOutput = $out; RedirectStandardError = "$out.err"; NoNewWindow = $true; PassThru = $true }
  if ($in -ne '-') { $sp.RedirectStandardInput = $in }
  $p = Start-Process @sp
  $null = $p.Handle
  Start-Sleep -Milliseconds 300
  try { $p.PriorityClass = 'BelowNormal' } catch {}
  $p.WaitForExit()
  $secs = [int]((Get-Date) - $t0).TotalSeconds
  Add-Content -Path 'jobs3.log' -Value ("{0} exit {1} {2}s {3}" -f $out, $p.ExitCode, $secs, $line)
  if ($p.ExitCode -ne 0) { Add-Content -Path 'jobs3.log' -Value "STOP: nonzero exit"; break }
}
Add-Content -Path 'jobs3.log' -Value "DONE $JobFile"
