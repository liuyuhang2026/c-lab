import subprocess

QEMU_CMD = [
    "qemu-system-arm",
    "-M", "lm3s6965evb",
    "-nographic",
    "-kernel", "testfw.elf",
]

def run_firmware(timeout=5):
    """启动QEMU跑测试固件，抓串口输出。
    超时=固件跑完进while(1)的正常形态"""
    try:
        result = subprocess.run(QEMU_CMD, capture_output=True, text=True, timeout=timeout)
        return result.stdout
    except subprocess.TimeoutExpired as e:
        out = e.stdout
        if isinstance(out, bytes):
            out = out.decode(errors="replace")
        return out or ""