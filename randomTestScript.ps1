#Runs testrandom batches on seeds from seed 1 to a defined seed

$seed = 1
$maxSeed = 200
$batchSize = 5000

while ($seed -le $maxSeed){
    .\build\testRandom.exe $seed $batchSize build\randomLogs

    # Exit code 0: clean
    # Exit code 2: encountered exceptions that testRandom logs
    # Exit code 1: exit error (bad call, file failiure)
    # anything else is a crash
    if($LASTEXITCODE -ne 0 -and $LASTEXITCODE -ne 2){
        Copy-Item .\build\randomLogs\curr_game.txt ".\build\randomLogs\testCRASH_seed$seed.txt"
        Add-Content .\build\randomLogs\summary.log "Attempted to generate batch of $batchSize procedural test files.`nTest crashed with exit code $LASTEXITCODE."
    }

    # Run the last game of the batch through real main's test mode
    Get-Content .\build\randomLogs\curr_game.txt | .\build\hexLauncher.exe --test | Out-Null

    # main returns 0 anything else is a crash
    if ($LASTEXITCODE -ne 0) {
        Copy-Item .\build\randomLogs\curr_game.txt ".\build\randomLogs\mainCRASH_seed$seed.txt"
        Add-Content .\build\randomLogs\summary.log "Main test mode crashed on seed $seed with exit code $LASTEXITCODE."
    }

    Write-Host "Completed batch of size $batchSize on seed $seed"
    $seed++
}