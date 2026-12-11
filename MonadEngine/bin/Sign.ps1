##########################################################################
### Copyright © Wlodzimierz O. Kubera. Licensed under the MIT License. ###
##########################################################################

if ($args.length -ne 1)
{
	Write-Error "${MyInvocation.MyCommand.Name}: Incorrect number of parameters, should be: <File to sign>"
	[System.Console]::Beep()
	exit 1
}

. (Join-Path $PSScriptRoot 'Say.ps1') 'Enter the pin-code'
signtool.exe sign /n "Open Source Developer Wlodzimierz O. Kubera" /tr http://time.certum.pl /td SHA256 /fd SHA256 $args[0]