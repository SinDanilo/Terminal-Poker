$RootDir = Split-Path -Parent $MyInvocation.MyCommand.Path

$ServerName = "server"
$ClientName = "client"

$ServerDir = Join-Path $RootDir $ServerName
$ClientDir = Join-Path $RootDir $ClientName
$SharedDir = Join-Path $RootDir "shared"
$SystemDir = Join-Path $SharedDir "system"

$BuildDir = Join-Path $RootDir "build"

$IncludeDirs = @(
    "."
    "./include/"
)

$ServerIncludes = $IncludeDirs | ForEach-Object { "-I$ServerDir/" + "$_" }
$ClientIncludes = $IncludeDirs | ForEach-Object { "-I$ClientDir/" + "$_" }

$Libs = @(
    "-lWs2_32"
)

$Flags = @(
    "-DWINDOWS"

    "-I$SharedDir"
    "-Wall"
    "-Wextra"
    "-pedantic"
    
    "-Wno-unused-parameter"
    "-Wno-sign-compare"
    "-Wno-missing-field-initializers"
    "-Wno-format"

    ## Debug
    "-g"
    ## Prod
    # "-O2"
)

New-Item -Type Directory -Force -Path "$BuildDir" | Out-Null

### Sources
$ClientSources = @()
$ServerSources = @()

$ServerSources += Get-ChildItem -Path $(Join-Path "$ServerDir" "src") -File -Recurse -Force | Select-Object -ExpandProperty FullName
$ClientSources += Get-ChildItem -Path $(Join-Path "$ClientDir" "src") -File -Recurse -Force | Select-Object -ExpandProperty FullName

### Networking code compiled once
$NetworkingObj = $(Join-Path "$BuildDir" "networking.o")
if(!$(Test-Path $NetworkingObj)){
    g++ $(Join-Path "$SharedDir" "networking.cpp") $Flags -c -o $NetworkingObj
}
### Platform code compiled once
$SystemObj = $(Join-Path "$BuildDir" "system.o")
if(!$(Test-Path $SystemObj)){
    gcc $(Join-Path "$SystemDir" "io.c") $Flags -c -o $SystemObj
}

$ServerSources += $NetworkingObj
$ClientSources += $NetworkingObj
$ClientSources += $SystemObj

# Write-Output "Server sources: " $ServerSources
# Write-Output "Client sources: " $ClientSources

### Compiling server
# g++ $ServerSources $Flags $ServerIncludes $Libs -o $(Join-Path $BuildDir $ServerName)

### Compiling client
echo "$ClientSources" "$Flags" "$ClientIncludes" "$Libs" "-o" (Join-Path $BuildDir $ClientName)
g++ $ClientSources $Flags $ClientIncludes $Libs -o (Join-Path $BuildDir $ClientName)