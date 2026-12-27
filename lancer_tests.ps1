# Lance tous les tests du depot : construit, puis execute chaque programme de test.
# Utilisation : .\lancer_tests.ps1
jenga build
if ($LASTEXITCODE -ne 0) { Write-Host "ECHEC : la construction a echoue"; exit 1 }

$echecs = 0
$tests = @(
    ".\Build\Bin\Debug-Windows\tests\tests.exe",
    ".\Build\Bin\Debug-Windows\tests_son\tests_son.exe"
)
foreach ($t in $tests) {
    & $t
    $code = $LASTEXITCODE
    if ($code -eq 0) { Write-Host "OK     $t" }
    else { Write-Host "ECHEC  $t (verification numero $code)"; $echecs++ }
}
if ($echecs -eq 0) { Write-Host "Tous les tests passent." } else { exit 1 }
