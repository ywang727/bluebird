import shutil
import subprocess
import sys

from invoke.tasks import task

sys.stdout.reconfigure(encoding="utf-8")  # type: ignore
sys.stderr.reconfigure(encoding="utf-8")  # type: ignore

# Configure the default board and application directory
# BOARD = "nrf52840dk/nrf52840"
BOARD = "bluebird/nrf52840"
# BOARD = "native_sim"
APP_DIR = "app"


@task
def build(c, pristine=False):
    """Build the application. Use -p to force a pristine build: inv build -p"""
    p_flag = "-p always" if pristine else ""
    cmd = f"west build {p_flag} --sysbuild -b {BOARD} "
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def pris(c):
    """Clean the build directory and perform a pristine build"""
    print("Cleaning the old build directory...")

    shutil.rmtree("build", ignore_errors=True)

    build(c, pristine=True)


@task
def clean(c):
    """Clean intermediate build files while keeping the CMake cache"""
    cmd = "west build -t clean"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def flash(c):
    """Flash the firmware to the development board"""
    # cmd = "west flash -r jlink"
    cmd = "west flash -r nrfjprog"

    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def menu(c):
    """Open the Zephyr graphical configuration menu (menuconfig)"""
    # cmd = "winpty west build -t menuconfig"
    # print(f"Running: {cmd}")
    # c.run(cmd, pty=False)
    cmd = ["west", "build", "-t", "menuconfig"]
    print(f"Running: {' '.join(cmd)}")

    subprocess.run(cmd, check=True)


@task
def size(c):
    """Display RAM and ROM memory usage reports"""
    print("Generating RAM report...")
    c.run("west build -t ram_report", pty=False)

    print("\nGenerating ROM report...")
    c.run("west build -t rom_report", pty=False)


@task
def dfu_setup(c, port):
    """Set up the MCUmgr connection profile. Usage: inv dfu-setup COM17"""
    c.run("mcumgr conn delete bluebird", warn=True, pty=False)
    cmd = f'mcumgr conn add bluebird type="serial" connstring="dev={port},baud=115200"'
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def dfu_list(c):
    """List the firmware images on the board"""
    cmd = "mcumgr -c bluebird image list"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def dfu_upload(c):
    """Upload the signed application binary to the board's slot1"""
    bin_file = "build/app/zephyr/zephyr.signed.bin"
    cmd = f"mcumgr -c bluebird image upload {bin_file}"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def dfu_test(c, hash):
    """Mark the uploaded slot1 firmware as test. Usage: inv dfu-test <hash>"""
    cmd = f"mcumgr -c bluebird image test {hash}"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def dfu_reset(c):
    """Trigger a soft reset on the board to run MCUboot image swap"""
    cmd = "mcumgr -c bluebird reset"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)


@task
def dfu_confirm(c):
    """Confirm the currently running firmware to make it permanent"""
    cmd = "mcumgr -c bluebird image confirm"
    print(f"Running: {cmd}")
    c.run(cmd, pty=False)
