## Kernel Mode driver

### BUILD
sys: Win7 ddk x64 checked build command prompt: build
exe: from the root of the repo
-- md build; cd build; cmake ..
-- cmake --build . --config RelWithDebInfo

### Install
copy km.sys to c:\windows\system32\drivers
sc create km type= kernel start= demand error= normal binPath= System32\Drivers\km.sys DisplayName= "KMD"

### on the VM
bcdedit /debug on
bcdedit /bootdebug on
bcdedit /dbgsettings serial debugport:1 baudrate:115200
reboot
"C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\windbg.exe" -k com:pipe,port=\\.\pipe\p1,resets=0,reconnect