import subprocess

QEMU_CMD = [
    "qemu-system-arm",
    "-M", "lm3s6965evb",
    "-nographic",
    "-kernel", "testfw.elf",
]

LINUX_CMD = ["./test_linux"]


def run_firmware(mode="qemu", timeout=5):
    """mode='qemu' 跑裸机固件，mode='linux' 跑Linux用户态程序"""
    cmd = QEMU_CMD if mode == "qemu" else LINUX_CMD
    try:
        result = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
        return result.stdout
    except subprocess.TimeoutExpired as e:
        out = e.stdout
        if isinstance(out, bytes):
            out = out.decode(errors="replace")
        return out or ""
