#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include "kprobe.skel.h"   // generated from kprobe.bpf.o by bpftool

static volatile sig_atomic_t stop;

static void on_sigint(int sig)
{
	(void)sig;
	stop = 1;
}

int main(void)
{
	// Opening and loading the verifier checks the BPF code here.
	struct kprobe_bpf *skel = kprobe_bpf__open_and_load();
	if (!skel) {
		fprintf(stderr, "Failed to open/load BPF program\n");
		return 1;
	}

	// attach to kprobe, from now on the kernel runs handle_unlink() on every delete.
	if (kprobe_bpf__attach(skel)) {
		fprintf(stderr, "Failed to attach kprobe\n");
		kprobe_bpf__destroy(skel);
		return 1;
	}

	signal(SIGINT, on_sigint);
	printf("Attached. Delete a file, and watch the output with:\n"
	       "  sudo cat /sys/kernel/debug/tracing/trace_pipe\n"
	       "Press Ctrl+C to stop.\n");

	while (!stop)
		sleep(1);

	// detach and unload
	kprobe_bpf__destroy(skel);
	return 0;
}
