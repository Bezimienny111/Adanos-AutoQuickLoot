# SPDX-License-Identifier: MPL-2.0
param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk",[string]$OutDir="$PSScriptRoot\dist",
      [ValidatePattern('^[0-9]+\.[0-9]+\.[0-9]+$')][string]$Version='0.1.2')
$ErrorActionPreference='Stop'
& "$PSScriptRoot\build.ps1" -Sdk $Sdk
. "$Sdk\Pack.ps1"
New-AdanosArchive $OutDir "Adanos-AutoQuickLoot-$Version" @{
    'AdanosDocs/AutoQuickLoot-LICENSE.txt'="$PSScriptRoot\LICENSE"
    'AdanosPlugins/AutoQuickLoot.dll'="$PSScriptRoot\build\AutoQuickLoot.dll"
    'AutoQuickLoot.ini.example'="$PSScriptRoot\AutoQuickLoot.ini"
    'AdanosDocs/AutoQuickLoot.md'="$PSScriptRoot\README.md"
}
