# Learning eBPF
In this repo I have a few translation units where I am learning how to use eBPF, mostly for scheduler interaction from the user-space


## Architecture
To learn how to write eBPF programs and attach them to hooks, I created a Linux VM using Lima as follows:

1. Create and start the VM (4vCPUs, 8GB RAM, Ubuntu:26.04): `limactl start --name=<vm-name> --cpus=4 --memory=8 template:ubuntu-26.04`
2. Open a shell inside the VM: `limactl shell <vm-name>`