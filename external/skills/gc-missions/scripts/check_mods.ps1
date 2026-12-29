# Compare active branches without changing HEAD, the index, working files or FETCH_HEAD.
param(
    [ValidateSet('Lobby','Core','Units','Missions','Workshop')][string[]]$Only,
    [switch]$Final, [switch]$Fresh
)

. (Join-Path $PSScriptRoot '../../../source/tools/GC-ModWorkflow.ps1')
$lobby = Join-Path (Get-Location).Path 'addon.gproj'
$maxHours = if ($Final) { 1 } else { 8 }
$failed = $false
$behind = $false

foreach ($addon in (Get-GcAddons $lobby)) {
    $name = if ($addon.Key -eq 'Lobby2') { 'Lobby' } else { $addon.Key -replace '^GlobalConflicts','' }
    if ($Only -and $name -notin $Only) { continue }
    try {
        $root = Get-Checkout $addon.Project $addon.Guid
        $base = if ($addon.Key -eq 'Lobby2') { 'main' } else { 'dev' }
        $branch = Git $root @('symbolic-ref','--short','HEAD')
        $head = Git $root @('rev-parse','HEAD')
        $ref = "refs/gc-sync/$($addon.Repo)/$base"
        # Keep fetch metadata with Git. Cache only the canonical tip, never a branch verdict.
        $dir = Git $root @('rev-parse','--absolute-git-dir')
        $stamp = Join-Path $dir "GC_SYNC_$($addon.Guid)_$base"
        $cached = $false
        if (!$Fresh -and [IO.File]::Exists($stamp)) {
            $age = ([DateTime]::UtcNow - [IO.File]::GetLastWriteTimeUtc($stamp)).TotalHours
            $tip = Git $root @('for-each-ref','--format=%(objectname)',$ref)
            $cached = $age -ge 0 -and $age -lt $maxHours -and $tip -and $tip -ceq [IO.File]::ReadAllText($stamp)
        }
        if (!$cached) {
            [IO.File]::WriteAllText($stamp, '')
            $url = "https://github.com/$($addon.Repo).git"
            $null = Git $root @('fetch','--quiet','--no-tags','--no-recurse-submodules','--no-write-fetch-head',$url,"refs/heads/${base}:$ref")
            $tip = Git $root @('rev-parse','--verify',"$ref^{commit}")
            [IO.File]::WriteAllText($stamp, $tip)
        }
        $null = Git $root @('merge-base',$head,$tip)
        $ahead,$missing = (Git $root @('rev-list','--left-right','--count',"$head...$tip")) -split '\s+'
        if ((Git $root @('rev-parse','HEAD')) -ne $head -or (Git $root @('symbolic-ref','--short','HEAD')) -cne $branch) {
            throw 'Checkout changed during comparison. Check again.'
        }
        $source = if ($cached) { 'cached' } else { 'fetched' }
        if ([int]$missing -gt 0) { $behind = $true }
        "$name $branch HEAD=$head target=$($addon.Repo)/$base tip=$tip ($source) ahead=$ahead missing=$missing"
    } catch {
        $failed = $true
        Write-Warning "$name unverified. $($_.Exception.Message)"
    }
}
if ($failed) { exit 1 }
if ($behind) { exit 2 }
exit 0
