# ZHO-RecordsUpload.ps1 -- sends the public record book to GitHub, where the website reads it (2026-12-26).
#
# Runs on the game server, outside the game: Task Scheduler, every 5 minutes. It does nothing when the file didn't change.
# It sends one file, records.json, to a branch of its own. That branch always holds one single commit, so a name staff took out of the
# book doesn't live on in the history. It never touches any other branch.
#
# THE KEY NEVER GOES IN THIS FOLDER OR IN THE GAME PROJECT: both are public. It is an SSH key that only the server has.
#
# Once, before the first run:
#   1. On the server:  ssh-keygen -t ed25519 -f C:\ZuluhotelOmega-private\records_key -N '""'
#   2. On GitHub, in the website project: Settings, Deploy keys, Add deploy key: paste records_key.pub and tick "Allow write access".
#   3. Protect the main and dev branches there (Settings, Branches), so this key can't change the website itself. main already was on 2026-12-26.
#   4. Run this script once by hand and look at the branch on GitHub.
#   5. Task Scheduler:  powershell.exe -NoProfile -ExecutionPolicy Bypass -File <this file>
#
# The website then reads:  https://raw.githubusercontent.com/Andries1985/zuluhotel_omega_3_website/records-data/records.json
# GitHub may hand out a copy that is up to five minutes old.

param(
    [string]$Source  = 'C:\ZuluhotelOmega\pkg\opt\records\records.json',
    [string]$Key     = 'C:\ZuluhotelOmega-private\records_key',
    [string]$Work    = 'C:\ZuluhotelOmega-private\records-upload',
    [string]$Project = 'git@github.com:Andries1985/zuluhotel_omega_3_website.git',
    [string]$Branch  = 'records-data'
)

$ErrorActionPreference = 'Stop'
if ($Branch -in 'main', 'master', 'dev') { throw 'This script replaces its whole branch. Never point it at main or dev.' }
if (-not (Test-Path -LiteralPath $Source)) { Write-Output 'The game has not written records.json yet.'; exit 0 }
if (-not (Test-Path -LiteralPath $Key))    { throw "The key is missing: $Key" }

# half a file is worse than an old one
# read once: the mark in last-sent.txt has to belong to what was sent, also when the game writes a new file meanwhile
$bytes = [IO.File]::ReadAllBytes($Source)
$text  = (New-Object Text.UTF8Encoding $false).GetString($bytes)
try { $null = $text | ConvertFrom-Json } catch { throw 'records.json is not complete, nothing was sent.' }

New-Item -ItemType Directory -Force -Path $Work | Out-Null
$sent  = Join-Path $Work 'last-sent.txt'
$print = [BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash($bytes)).Replace('-', '')
if ((Test-Path -LiteralPath $sent) -and ((Get-Content -LiteralPath $sent -Raw).Trim() -eq $print)) { exit 0 }

function Invoke-Git {
    # git writes ordinary messages to the error stream; only its exit code says whether it worked
    $ErrorActionPreference = 'Continue'
    $said = & git -C $script:folder @args 2>&1
    if ($LASTEXITCODE -ne 0) { throw "git $($args[0]) failed: $said" }
}

# a fresh, empty project every time: one commit, no history
$folder = Join-Path $Work 'send'
if (Test-Path -LiteralPath $folder) { Remove-Item -LiteralPath $folder -Recurse -Force }
New-Item -ItemType Directory -Path $folder | Out-Null
[IO.File]::WriteAllBytes((Join-Path $folder 'records.json'), $bytes)

$env:GIT_SSH_COMMAND = 'ssh -i "' + $Key.Replace('\', '/') + '" -o IdentitiesOnly=yes -o BatchMode=yes -o StrictHostKeyChecking=accept-new'
Invoke-Git init --quiet
Invoke-Git config user.name 'Zuluhotel Omega'
Invoke-Git config user.email 'records@localhost'
Invoke-Git config core.autocrlf false
Invoke-Git add records.json
Invoke-Git commit --quiet -m ('Record book ' + (Get-Date -Format 'yyyy-MM-dd HH:mm'))
Invoke-Git push --quiet --force $Project "HEAD:refs/heads/$Branch"

Set-Content -LiteralPath $sent -Value $print
Write-Output 'The record book was sent.'
