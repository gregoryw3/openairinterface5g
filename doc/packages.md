# OpenAirInterface Packages

## Create packages

### Step 1: open build folder

```bash
mkdir -p ~/openairinterface5g/cmake_targets/ran_build/build
cd ~/openairinterface5g/cmake_targets/ran_build/build
```

---
>**NOTE**
>
>In following steps, ninja can be used instead of cmake. 
>
---

### Step 2: cmake optioning

Choose between following options which ones you want

```bash
cmake ../../.. -DPACKAGING=ON # Insert your options here
```

- packaging **USRP**: -DOAI_USRP=ON -DPACKAGING_USRP=ON  
- packaging **LTE**: -DPACKAGING_LTE=ON 
- packaging **NR**: -DPACKAGING_NR=ON 
- packaging **COMMON**: -DPACKAGING_COMMON=ON -DENABLE_TELNETSRV=ON 
- packaging **PHYSIM**: -DPACKAGING_PHYSIM=ON 
- set packaging to **RPM**: -DPACKAGING_RPM=ON

### Step 3: build corresponding targets

```bash
cmake --build . --target # Insert your target list here
```
- **USRP**: oai_usrpdevif 
- **LTE**: lte-softmodem lte-uesoftmodem nvram conf2uedata usim 
- **NR**: nr-softmodem nr-uesoftmodem nr-cuup 
- **COMMON**: params_libconfig dfts oai_iqplayer params_yaml telnetsrv coding rfsimulator ldpc_orig ldpc vrtsim
- **PHYSIM**: polartest smallblocktest ldpctest nr_dlschsim nr_psbchsim nr_pucchsim nr_dlsim nr_prachsim nr_ulschsim nr_ulsim 

### Step 4: launch cpack

```bash
cpack
```

## Package installation

---
>**⚠️ ATTENTION ⚠️**
> 
>URIs (debian) / baseurl (redhat) may be modified in next versions 
---

### Debian packages with apt

```bash
sudo cat <<EOF | sudo tee /etc/apt/sources.list.d/oai.sources
Types: deb
URIs: https://debian-packages-a7fe24.eurecom.io
Suites: stable
Components: liboai-common liboai-usrp oai-lte oai-nr oai-physim
Trusted: yes
EOF
sudo apt update
```

To have executables **without debug symbols**: 

```bash
sudo apt install liboai-common liboai-usrp oai-lte oai-nr oai-physim
```

To have **debug symbols**:

```bash
sudo apt install liboai-common-dbgsym liboai-usrp-dbgsym oai-lte-dbgsym oai-nr-dbgsym oai-physim-dbgsym
```

### Rpm packages with dnf

 ```bash
sudo cat <<EOF > /etc/yum.repos.d/oai.repo
[gitlab-rpms]
name=OAI GitLab RPM Repo
baseurl=https://redhat-packages-d0e1f3.eurecom.io/
enabled=1
gpgcheck=0
EOF
sudo dnf clean all
sudo dnf makecache
```

To have executables **without debug symbols**:

```bash
sudo dnf install liboai-common liboai-usrp oai-lte oai-nr oai-physim
```

To have **debug symbols**:

```bash
sudo dnf install liboai-common-debuginfo liboai-usrp-debuginfo oai-lte-debuginfo oai-nr-debuginfo oai-physim-debuginfo
```

## Usage

### Use debug symbols

- Install gdb  with apt or dnf
- Install both stripped package and debug symbol one
- Use gbd on you executable, example: ```gdb --args /usr/bin/nr-softmodem -O /etc/openairinterface/nr/gnb.sa.band78.fr1.106PRB.usrpb210.conf -E --continuous-tx -A -2 --device.name oai_usrpdevif```
- Then use ```run```

## Systemd

Once installed, oai-nr and oai-lte have **services** which runs in systemd (**nr-softmodem** and **nr-cuup** for oai-nr and **lte-softmodem** for oai-lte), here is a list of useful **commands**:

- start
- stop
- restart
- reload
- status
- enable (enable service at boot)
- disable (disable service at boot)
- is-enabled

To use them:

```bash
sudo systemctl [command] [service]
```

By default configuration file are:
- **nr-softmodem**: `gnb.sa.band78.fr1.106PRB.usrpb210.conf (check [OAI gNB with COTS UE](./NR_SA_Tutorial_COTS_UE.md))`
- **nr-cuup**: `gnb-cuup.sa.f1.conf`
- **lte-softmodem**: `enb.band7.tm1.50PRB.usrpb210.conf`

---
>**NOTE**
>
>In order to change configuration file, select the one you want from /etc/openairinterface/nr (or other directory where
>configuration files are stored) and modify your service under /lib/systemd/system. 
>Then run ```sudo systemctl start daemon-reload && sudo systemctl restart nr-softmodem```
>
---

To access service logs:

```bash
sudo journalctl -u [service] --since "today"
```
