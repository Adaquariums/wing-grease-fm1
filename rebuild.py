#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Rebuild using the exact generated header set from this release."""
import os,sys,hashlib,shutil
from pathlib import Path
base=Path(__file__).resolve().parent
os.chdir(base)
os.environ.setdefault("JIELI_TOOLCHAIN",str(Path.home()/".jieli/toolchain"))
os.environ.setdefault("AC79_SDK",str(Path.home()/"fw-AC79_AIoT_SDK"))
sys.path.insert(0,str(base/"tools"))
import build
def bundled():
    for line in (base/"headers.sha256").read_text().splitlines():
        digest,name=line.split()
        if hashlib.sha256(Path(name).read_bytes()).hexdigest()!=digest:
            raise RuntimeError("Missing or changed header "+name)
build.generate=bundled
build.main()
out=base/"build/Wing-Grease-02-rc1.fwsc"
shutil.copyfile(base/"build/felucca.fwsc",out)
print(hashlib.sha256(out.read_bytes()).hexdigest(),out.name)

