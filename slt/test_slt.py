from runner import run_firmware

def test_firmware_boots_and_passes():
    output = run_firmware()
    assert "SLT-START" in output
    #固件启动成功
    assert "RESULT: PASS" in output
    #总判定通过
    assert "FAIL:" not in output
    #无单条失败

def test_add_group():
    output = run_firmware()
    assert "PASS: 1+1=2" in output
    assert "PASS: -1+1=0" in output
    assert "PASS: 100+23=123" in output