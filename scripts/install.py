import os
import tarfile
import zipfile
from os import path
from urllib.error import HTTPError
from urllib.request import urlretrieve
from pathlib import Path
import sys

SCRIPT_PATH = path.realpath(__file__)
LIB_PATH = path.join(path.dirname(path.dirname(SCRIPT_PATH)), "lib")
RAYLIB_PATH = path.join(LIB_PATH, "raylib")
VERSION = "5.5"
BASEURL = f"https://github.com/raysan5/raylib/releases/download/5.5/raylib-{VERSION}_"

BUILD_TYPES = {
    "linux_amd64": "linux_amd64.tar.gz",
    "linux_i386": "linux_i386.tar.gz",
    "macos": "macos.tar.gz",
    "webassembly": "webassembly.zip",
    "win32_mingw-w64": "win32_mingw-w64.zip",
    "win32_msvc16": "win32_msvc16.zip",
    "win64_mingw-w64": "win64_mingw-w64.zip",
    "win64_msvc16": "win32_msvc16.zip",
}


def download_file(url: str, outfile: str):
    print(f"Downloading ...\n:urL={url}")
    try:
        urlretrieve(url, outfile)
    except HTTPError as e:
        print(f"could not download from url: {url}")
        print(e.msg)
        sys.exit(1)


def check_if_exists():
    return path.isdir(RAYLIB_PATH)


def extract_file(filepath: str, extract_to: str):
    os.makedirs(extract_to, exist_ok=True)
    print(f"Extracting to {filepath}...")

    if filepath.endswith(".tar.gz"):
        with tarfile.open(filepath, "r:gz") as tar:
            tar.extractall(path=extract_to)
    elif filepath.endswith(".zip"):
        with zipfile.ZipFile(filepath, "r") as zip:
            zip.extractall(path=extract_to)


def is_type_zip(build_type: str):
    return build_type.endswith(".zip")


def download_raylib_deps(build_type: str):
    if check_if_exists():
        print("Raylib already exists, delete old version to continue!")
        return

    outpath = "raylib"
    if is_type_zip(build_type):
        outpath = outpath + ".zip"
    else:
        outpath = outpath + ".tar.gz"

    print("outpath:", outpath)

    url = BASEURL + build_type
    print("url:", url)
    download_file(url, outpath)

    os.makedirs(LIB_PATH, exist_ok=True)
    extract_file(outpath, LIB_PATH)

    print("Removing old files...")
    os.remove(outpath)

    print("Renaming files...")
    filename = path.basename(url)
    current_name = path.join(LIB_PATH, Path(filename).stem)
    new_path = path.join(LIB_PATH, "raylib")
    os.rename(current_name, new_path)

    print("Raylib done")


build_arg = sys.argv[1]
if build_arg not in BUILD_TYPES:
    print(f"'{build_arg} is not a valid build type'")
    print(f"'build type must be one of: {BUILD_TYPES.keys()}'")
    sys.exit(1)

build_type = BUILD_TYPES[build_arg]
download_raylib_deps(build_type)
