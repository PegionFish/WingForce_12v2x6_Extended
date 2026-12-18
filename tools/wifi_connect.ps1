param(
    [string]$Ssid = "",
    [string]$Password = "",
    [switch]$Disconnect,
    [switch]$Status
)
$ErrorActionPreference = "Stop"
if ($Status) {
    netsh wlan show interfaces
    exit 0
}
if ($Disconnect) {
    netsh wlan disconnect
    exit 0
}
if (-not $Ssid -or -not $Password) {
    Write-Error "Ssid and Password are required"
    exit 2
}
$xml = @"
<?xml version="1.0"?>
<WLANProfile xmlns="http://www.microsoft.com/networking/WLAN/profile/v1">
    <name>$Ssid</name>
    <SSIDConfig>
        <SSID>
            <name>$Ssid</name>
        </SSID>
    </SSIDConfig>
    <connectionType>ESS</connectionType>
    <connectionMode>manual</connectionMode>
    <MSM>
        <security>
            <authEncryption>
                <authentication>WPA2PSK</authentication>
                <encryption>AES</encryption>
                <useOneX>false</useOneX>
            </authEncryption>
            <sharedKey>
                <keyType>passPhrase</keyType>
                <protected>false</protected>
                <keyMaterial>$Password</keyMaterial>
            </sharedKey>
        </security>
    </MSM>
</WLANProfile>
"@
$tmp = Join-Path $env:TEMP "wf_wifi_profile.xml"
Set-Content -Path $tmp -Value $xml -Encoding ASCII
netsh wlan add profile filename="$tmp" user=current | Out-Null
netsh wlan connect name="$Ssid" ssid="$Ssid" interface="Wi-Fi"
