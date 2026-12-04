# 说明
KLC(Kernel Level Context)是一款Linux内核SPF运行时.  
SPF文件: 是一种和系统无关的通用文件格式,只要系统上存在运行时,即可运行. 可以运行在内核态、用户态、windows、Linux、MacOS、嵌入式、uboot等各种支持SPF运行时的环境。 
只需要编译加载KLC, 即可在Linux内核运行SPF文件.  

# 特点
1. 可以通过klcfunc实现自定义ebpf helper, 方便扩展ebpf功能. 
2. APP只需要编译一次, 即可在各种不同版本内核上运行, 无需再次编译(Run Anywhere). 
3. APP无需发布源代码, 只需要发布编译后的文件, 用户无需编译即可加载使用APP. 
4. 一个APP可以加载为多个实例, 也可同时加载多个APP的不同版本, 方便不断流升级.  
5. 兼容性良好, 部分APP即可在用户态运行, 又可在内核态运行, 方便调试稳定后下发到内核.

# 编译
```
./build_ko.sh   #编译内核模块 
```

# 加载环境到内核
```
cd bin
sudo ./loadklc.sh
cd -
```

# 测试
```
cd bin

#运行hello world
sudo ./samples/test_hello_world.sh

#在XDP程序中调用自定义函数
sudo ./samples/test_klcfunc.sh eth0

#kernel TCP Echo
sudo ./samples/test_tcp_echo.sh

#在内核中打印LUA信息
sudo ./app/lua/test_lua.sh

#在XDP程序中使用LUA
cd ../samples/luaxdp/
./build.sh
cd -
sudo ./samples/test_luaxdp.sh eth0

#监控出向和入向的HTTP请求, 并将进程名/进程号/域名打印出来 
sudo ./spf/kapp/http_sniffer_load.sh

#监控出向和入向的SSL请求, 并将进程名/进程号/SNI打印出来 
sudo ./spf/kapp/sni_sniffer_load.sh

#内核发送测试报文 
sudo ./klctool load spf spf/kapp/pktgen.spf -r
#设置目标MAC地址 
sudo ./klctool run pktgen dmac 01:02:03:04:05:06
#开启测试, 例如: 发包接口配置为eth0, 4个发包线程 
sudo ./klctool run pktgen start eth0 4
#设置Burst以提高发包性能, 例如设置为256 
sudo ./klctool run pktgen burst 256
#显示状态 
sudo ./klctool run pktgen show
#停止发包 
sudo ./klctool run pktgen stop
#卸载pktgen
sudo ./klctool unload instance pktgen

#DNS过滤
sudo ./klctool load spf spf/kapp/dnsblock.spf -r
#添加黑名单规则, 阻断对example.com及其子域名的解析
sudo ./klctool run dnsblock add rule example.com
#显示规则, 显示格式为"域名 : 匹配次数"
sudo ./klctool run dnsblock show rule
#删除规则
sudo ./klctool run dnsblock del rule example.com
#卸载dnsblock
sudo ./klctool unload instance dnsblock

#DNS Doctor, 将指定域名解析为指定IP地址
sudo ./klctool load spf spf/kapp/dnsdoctor.spf -r
#设置IP地址
sudo ./klctool run dnsdoctor ip 1.1.1.1
#添加域名规则, 将example.com及其子域名解析为指定IP
sudo ./klctool run dnsdoctor add rule example.com
#显示规则, 显示格式为"域名 : 匹配次数"
sudo ./klctool run dnsdoctor show rule
#删除规则
sudo ./klctool run dnsdoctor del rule example.com
#卸载dnsdoctor
sudo ./klctool unload instance dnsdoctor

#IP白名单, 只允许中国IP报文访问
sudo ./klctool load spf spf/kapp/ipwlist.spf -r
#卸载
sudo ./klctool unload instance ipwlist

#门禁系统, 外部访问者敲门之后才能访问本机
#门禁系统依赖XDP事件, 加载XDP事件模块
cd evob_ev
sudo ./load_xdp_ev.sh 您的网卡名  #门禁将作用在指定网卡上
cd ..
#加载门禁系统
sudo ./klctool load spf spf/kapp/doorbell.spf -r
#设置门禁端口, 不设置则默认为8081
sudo ./klctool run doorbell checkport 8081
#设置密码, 不设置则默认密码为空. 以123456密码为例
sudo ./klctool run doorbell password 123456
#设置门禁作用端口
sudo ./klctool run doorbell add port 80    #80端口开启门禁
sudo ./klctool run doorbell add port 443   #443端口开启门禁
sudo ./klctool run doorbell add port 1000 2000   #1000-2000端口开启门禁
#此时从外部就不能再访问对应端口了, 需要敲门后才能访问, 敲门命令如下:
curl --ipv4 http://地址:8181/123456  #向目标地址的8081端口敲门, 敲门密码为123456
#卸载门禁
sudo ./klctool unload instance doorbell

#驱动示例
sudo ./klctool load spf drivers/snull.spf
sudo ./klctool load spf drivers/snull.spf -i snull2
ip link
sudo ./klctool unload instance snull
sudo ./klctool unload instance snull2

cd -
```

# 程序说明
| 名称 | 说明 |
| --- | --- |
| samples/hello_world| KLC Hello World 程序 |
| samples/klcfunc | 使用EBPF扩展EBPF Helper功能 |
| samples/tcp_echo| kernel TCP Echo |
| samples/klua | 在内核中打印LUA信息 |
| samples/luaxdp | 在XDP程序中使用LUA |
| spf/kapp/sniffer | 监控本机请求的HTTP域名, 并将进程名/进程号/域名打印出来 |
| spf/kapp/pktgen | 内核发包工具 |
| spf/kapp/dnsblock | DNS过滤 |
| spf/kapp/dnsdoctor | 将指定域名解析为指定IP地址 |
| spf/kapp/ipwlist | IP白名单 |
| spf/kapp/doorbell | 门禁敲门系统 |
| spf/drivers/snull | 简单的网络设备驱动 |

