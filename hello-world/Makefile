# Build steps: vmlinux.h -> kprobe.bpf.o -> kprobe.skel.h -> kprobe
BPFTOOL ?= bpftool
ARCH := $(shell uname -m | sed 's/x86_64/x86/; s/aarch64/arm64/')

.PHONY: all clean

all: kprobe

# All kernel type definitions, dumped from the running kernel's BTF info (whether bare metal or VM)
vmlinux.h:
	$(BPFTOOL) btf dump file /sys/kernel/btf/vmlinux format c > $@

# Compile the kernel-side code to BPF bytecode.
kprobe.bpf.o: kprobe.bpf.c vmlinux.h
	clang -g -O2 -target bpf -fms-extensions -Wno-microsoft-anon-tag -D__TARGET_ARCH_$(ARCH) -c $< -o $@

# Generate a C header that embeds the bytecode and gives typed load/attach functions.
kprobe.skel.h: kprobe.bpf.o
	$(BPFTOOL) gen skeleton $< > $@

# Compile the user-space loader and link it against libbpf.
kprobe: kprobe.c kprobe.skel.h
	cc -O2 -Wall $< -lbpf -lelf -lz -o $@

clean:
	rm -f vmlinux.h kprobe.bpf.o kprobe.skel.h kprobe


