$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
Push-Location $root
try {
    git lfs install --local
    if ($LASTEXITCODE -ne 0) { throw 'Git LFS initialization failed.' }
    $customHooks = git config --get core.hooksPath
    if ($customHooks) { throw 'A custom hooksPath exists. Merge the supplied pre-commit guard manually; it was not overwritten.' }
    $target = git rev-parse --git-path hooks/pre-commit
    $source = Join-Path $root '.githooks/pre-commit'
    if (Test-Path -LiteralPath $target) {
        if ((Get-FileHash $target).Hash -ne (Get-FileHash $source).Hash) {
            throw 'Existing pre-commit hook retained. Merge .githooks/pre-commit manually.'
        }
    } else {
        # Shell hooks must use LF even when the Windows checkout uses CRLF.
        $content = [IO.File]::ReadAllText($source).Replace("`r`n", "`n")
        [IO.File]::WriteAllText((Join-Path $root $target), $content, [Text.UTF8Encoding]::new($false))
    }
    Write-Output 'Git LFS and Android credential commit guard are ready.'
} finally { Pop-Location }
