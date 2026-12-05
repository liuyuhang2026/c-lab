from runner_dual import run_firmware


def test_firmware_boots_and_passes():
    output = run_firmware()
    assert "SLT-START" in output
    assert "RESULT: PASS" in output
    assert "FAIL:" not in output


# def test_add_group():
#     output = run_firmware()
#     assert "PASS: 1+1=2" in output
#     assert "PASS: -1+1=0" in output
#     assert "PASS: 100+23=123" in output


def test_div_group():
    output = run_firmware(mode="linux")
    assert "PASS: 1/1=1" in output
    assert "PASS: -1/1=-1" in output
    assert "PASS: 1/0保护" in output

def test_linux_version():
    output = run_firmware(mode="linux")
    assert "SLT-START" in output
    assert "RESULT: PASS" in output
    assert "FAIL:" not in output
    assert "PASS: 3x3=9" in output

def test_div_protection():
    output = run_firmware(mode="linux")
    assert "PASS: 1/0保护" in output

