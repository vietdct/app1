$path = 'c:\assignments\x64\Debug\data\printer_list.csv'
$lines = Get-Content -Path $path
$regex = 'Model\s*(\d+)'
$indices = @()
foreach ($l in $lines[1..($lines.Length-1)]) {
    if ($l -match $regex) { $indices += [int]$matches[1] }
}
if ($indices.Count -eq 0) { $start = 0 } else { $start = ($indices | Measure-Object -Maximum).Maximum + 1 }
$brands = @('HP','CANON','EPSON','OTHER')
$date = '2026-05-27 14:45:25'
$count = 1000
for ($i = 0; $i -lt $count; $i++) {
    $idx = $start + $i
    $guid = '{' + ([guid]::NewGuid().ToString().ToUpper()) + '}'
    $brand = Get-Random -InputObject $brands
    $w = Get-Random -Minimum 4 -Maximum 49
    $line = "$guid,Model $idx,$brand,$date,$w,ACTIVE"
    Add-Content -Path $path -Value $line
}
Write-Output "Appended $count rows to $path"
Get-Content -Path $path -Tail 5 | ForEach-Object { Write-Output $_ }
