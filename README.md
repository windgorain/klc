KLC (Kernel Level Context) is a Linux kernel SPF runtime.  
SPF file: It's a universal file format that's system-independent. As long as the runtime exists on the system, it can run. It can work in kernel mode, user mode, Windows, Linux, MacOS, embedded systems, uboot, and any other environment that supports the SPF runtime.  
You just need to compile and load KLC to run SPF files in the Linux kernel.  

# Features
1. You can use klcfunc to implement custom eBPF helpers, making it easy to extend eBPF functionality. 
2. The app only needs to be compiled once and can run on various kernel versions without compiling again (Run Anywhere). 
3. The app doesn't need to release source code—just the compiled files are enough, and users can load and use the app without compiling. 
4. One app can be loaded as multiple instances, and different versions of multiple apps can be loaded simultaneously, making seamless upgrades easy. 
5. Good compatibility: some apps can run in user space or kernel space, which is convenient for debugging before rolling out to the kernel. 

# Compile
```
./build_ko.sh   #compile kernel ko module
```

# Load
```
cd bin
sudo ./loadklc.sh
cd -
```

# Test
```
cd bin

#hello world
sudo ./samples/test_hello_world.sh

#Calling a custom function in an XDP program
sudo ./samples/test_klcfunc.sh eth0

#kernel TCP Echo
sudo ./samples/test_tcp_echo.sh

#Print LUA information in the kernel
sudo ./app/lua/test_lua.sh

#Using LUA in XDP programs
sudo ./samples/test_luaxdp.sh eth0

# Monitor HTTP requests on this machine, and print out the process name/PID/domain
sudo ./spf/kapp/http_sniffer_load.sh

#Monitor SSL requests on this machine, and print out the process name/PID/SNI
sudo ./spf/kapp/sni_sniffer_load.sh

#load kernel pktgen
sudo ./klctool load spf spf/kapp/pktgen.spf -r
#set destination MAC address
sudo ./klctool run pktgen dmac 01:02:03:04:05:06
#start, eg: interface eth0, 4 workers
sudo ./klctool run pktgen start eth0 4
#set burst, eg: 256
sudo ./klctool run pktgen burst 256
#show status
sudo ./klctool run pktgen show
#stop
sudo ./klctool run pktgen stop
#unload pktgen
sudo ./klctool unload instance pktgen

#DNS filter
sudo ./klctool load spf spf/kapp/dnsblock.spf -r
#add rule
sudo ./klctool run dnsblock add rule example.com
#show rules, format: "domain-name : match-count"
sudo ./klctool run dnsblock show rule
#delete rule
sudo ./klctool run dnsblock del rule example.com
#unload dnsblock
sudo ./klctool unload instance dnsblock

#DNS Doctor
sudo ./klctool load spf spf/kapp/dnsdoctor.spf -r
#set IP address
sudo ./klctool run dnsdoctor ip 1.1.1.1
#add rule
sudo ./klctool run dnsdoctor add rule example.com
#show rules, format: "domain-name : match-count"
sudo ./klctool run dnsdoctor show rule
#delte rule
sudo ./klctool run dnsdoctor del rule example.com
#unlaod dnsdoctor
sudo ./klctool unload instance dnsdoctor

#IP white list
sudo ./klctool load spf spf/kapp/ipwlist.spf -r
#unload
sudo ./klctool unload instance ipwlist

#doorbell system, External visitors can only access this device after knocking
#doorbell system relies on XDP events, so load the XDP event module.
cd evob_ev
sudo ./load_xdp_ev.sh 您的网卡名  #门禁将作用在指定网卡上
cd ..
#load doorbell system
sudo ./klctool load spf kapp/spf/doorbell.spf -r
#set doorbell check port, default 8081
sudo ./klctool run doorbell checkport 8081
#set password
sudo ./klctool run doorbell password 123456
#set ports
sudo ./klctool run doorbell add port 80          #Port 80 opens doorbell
sudo ./klctool run doorbell add port 443         #Port 443 opens doorbell
sudo ./klctool run doorbell add port 1000 2000   #Ports 1000-2000 opens doorbell
#the corresponding port can no longer be accessed from the outside; you need to knock before you can access it:
curl --ipv4 http://地址:8181/123456  #Knock on port 8081 of the target address, the knock password is 123456
#unload doorbell
sudo ./klctool unload instance doorbell

#Driver Example
sudo ./klctool load spf drivers/snull.spf
sudo ./klctool load spf drivers/snull.spf -i snull2
ip link
sudo ./klctool unload instance snull
sudo ./klctool unload instance snull2

cd -
```

# Example Program Description
| Name | Description |
| --- | --- |
| samples/hello_world | KLC Hello World Program |
| samples/klcfunc | Use EBPF to extend EBPF Helper functions |
| samples/tcp_echo| kernel TCP Echo |
| samples/klua | Print LUA info in the kernel |
| samples/luaxdp | Use LUA in XDP programs |
| spf/kapp/sniffer | Monitor HTTP requested by the local machine, and print the process name/ID/domain |
| spf/kapp/pktgen | kernel sending packet tool |
| spf/kapp/dnsblock | DNS Filter |
| spf/kapp/dnsdoctor | Map a specific domain name to a specific IP address |
| spf/kapp/ipwlist | IP white list |
| spf/kapp/doorbell | doorbell system |
| spf/drivers/snull | Simple network device driver |

