#!/usr/bin/env python3
"""第四步：每个章节打一个 zip，文件名 = 章节名（对应老师要求的"压缩命名为章节名"）。

用 Python 的 zipfile 而不是系统 zip 命令，是为了把文件名按 UTF-8 写进去
（Windows 自带解压才认，不会变成乱码）。
"""
import sys
import zipfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
OUT = HERE.parent.parent / "数据结构刷题截图"

def main() -> int:
    if not OUT.is_dir():
        print(f"没找到目录 {OUT}，先跑 step3_shots.mjs")
        return 1

    zips = []
    for chapter_dir in sorted(p for p in OUT.iterdir() if p.is_dir()):
        images = sorted(
            f for f in chapter_dir.iterdir()
            if f.suffix.lower() in (".png", ".jpg", ".jpeg")
        )
        if not images:
            continue
        zpath = OUT / f"{chapter_dir.name}.zip"
        with zipfile.ZipFile(zpath, "w", zipfile.ZIP_DEFLATED) as z:
            for f in images:
                # 只写文件名，解压后就是一堆图片，不套一层目录
                z.write(f, arcname=f.name)
        size = zpath.stat().st_size / 1024 / 1024
        print(f"{zpath.name:24s} {len(images):3d} 张  {size:6.1f} MB")
        zips.append(zpath)

    print(f"\n共 {len(zips)} 个压缩包，输出目录：{OUT}")
    return 0

if __name__ == "__main__":
    sys.exit(main())
