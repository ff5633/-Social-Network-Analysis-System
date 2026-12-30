"""Run with an absolute or relative path to the compiled console executable."""
from pathlib import Path
import subprocess
import sys
import tempfile

exe = Path(sys.argv[1]).resolve()
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    def run(commands):
        return subprocess.run([exe], cwd=root, input=commands.encode(), stdout=subprocess.PIPE,
                              timeout=15, check=True).stdout.decode("utf-8", errors="replace")

    report = root / "friends_report.csv"
    users = root / "users.txt"
    friends = root / "friends.txt"
    users.write_text('001|张,"三"||2026-01-01\n002|=1+1||2026-01-02\n003|王五||2026-01-03\n',
                     encoding="utf-8")
    friends.write_text("001|002|1735689600\n001|003|1735689601\n002|003|1735689602\n", encoding="utf-8")
    run("5\n1\n0\n0\n")
    assert not report.exists()
    assert len(friends.read_text(encoding="utf-8").splitlines()) == 3
    assert '张,"三"' in users.read_text(encoding='utf-8')
    assert "加载成功" in run("0\n")
    run("2\n2\n001\n002\n0\n0\n")
    assert len(friends.read_text(encoding="utf-8").splitlines()) == 2
    assert not report.exists() and not (root / "friends_report.csv.tmp").exists()
    friends.write_text("001|999|1735689600\n",encoding="utf-8")
    assert "加载失败" in run("0\n")
    assert friends.read_text() == "001|999|1735689600\n"
print("Console round-trip checks passed.")
