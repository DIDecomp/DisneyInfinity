#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "SQIE4Q",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-enc SJIS",  # For Wii compilers, replace with `-enc SJIS`
    "-i include",
    "-i include/stl",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto,deferred",
    "-func_align 4",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

cflags_game = [
    *cflags_base,
    "-lang c++",
    "-O4,s",
    "-use_lmw_stmw on",
    "-func_align=16",
    "-str pool,readonly,reuse",
]

config.linker_version = "Wii/1.7"

cflags_dolphin = [
    *cflags_base,
    "-ipa file",
    "-fp_contract off",
    "-i include/stl/internal",
    "-i include/revolution/BTE",
]
# Helper function for Dolphin libraries
def DolphinLibWii(lib_name: str, objects: List[Object], aligned: bool = True) -> Dict[str, Any]:
    func_align = "16" if aligned else "4"
    return {
        "lib": lib_name,
        "mw_version": "Wii/1.0",
        "cflags": [*cflags_dolphin, f"-func_align {func_align}"],
        "progress_category": "sdk",
        "objects": objects,
    }
def DolphinLibGC(lib_name: str, objects: List[Object], aligned: bool = True) -> Dict[str, Any]:
    func_align = "16" if aligned else "4"
    return {
        "lib": lib_name,
        "mw_version": "GC/3.0a3.3",
        "cflags": [*cflags_dolphin, f"-func_align {func_align}"],
        "progress_category": "sdk",
        "objects": objects,
    }

# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(Matching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
    # most of these are nonmatching because when they are added, they cause the
    #   next TU to be unpadded.
    # __ppc_eabi_init & OS.c is true nonmatching
    # OSCache is dropping DCZeroRange for seemingly no reason, even with FORCEACTIVE
    DolphinLibWii("OS", [
        Object(NonMatching, "revolution/OS/__start.c"),
        Object(NonMatching, "revolution/OS/__ppc_eabi_init.c"),
        Object(NonMatching, "revolution/OS/OS.c"),
        Object(Matching, "revolution/OS/OSAlarm.c"),
        Object(Matching, "revolution/OS/OSArena.c"),
        Object(Matching, "revolution/OS/OSAudioSystem.c"),
        Object(Matching, "revolution/OS/OSCache.c"),
        Object(Matching, "revolution/OS/OSContext.c"),
        Object(Matching, "revolution/OS/OSError.c"),
        Object(NonMatching, "revolution/OS/OSExec.c"),
        Object(NonMatching, "revolution/OS/OSFatal.c"),
        Object(NonMatching, "revolution/OS/OSFont.c"),
        Object(Matching, "revolution/OS/OSInterrupt.c"),
        Object(NonMatching, "revolution/OS/OSLink.c"),
        Object(Matching, "revolution/OS/OSMessage.c"),
        Object(NonMatching, "revolution/OS/OSMemory.c"),
        Object(Matching, "revolution/OS/OSMutex.c"),
        Object(Matching, "revolution/OS/OSReboot.c"),
        Object(NonMatching, "revolution/OS/OSReset.c"),
        Object(Matching, "revolution/OS/OSRtc.c"),
        Object(NonMatching, "revolution/OS/OSSemaphore.c"),
        Object(Matching, "revolution/OS/OSSync.c"),
        Object(NonMatching, "revolution/OS/OSThread.c"),
        Object(Matching, "revolution/OS/OSTime.c"),
        Object(Matching, "revolution/OS/OSIpc.c"),
        Object(Matching, "revolution/OS/OSStateTM.c"),
        Object(Matching, "revolution/OS/time.dolphin.c"),
        Object(NonMatching, "revolution/OS/OSPlayRecord.c"),
        Object(Matching, "revolution/OS/OSStateFlags.c"),
        Object(Matching, "revolution/OS/OSNet.c", extra_cflags=["-ipa function"]),
        Object(Matching, "revolution/OS/OSNandbootInfo.c"),
        Object(Matching, "revolution/OS/OSPlayTime.c"),
        Object(Matching, "revolution/OS/OSLaunch.c"),
    ]),
    DolphinLibGC("OS", [
        Object(Matching, "revolution/OS/OSUtf.c"),
    ]),
    DolphinLibWii("NET", [
        Object(Matching, "revolution/NET/crc.c"),
    ]),
    DolphinLibWii("AI", [
        Object(Matching, "revolution/AI/ai.c"),
    ]),
    DolphinLibWii("ARC", [
        Object(Matching, "revolution/ARC/arc.c"),
    ]),
    DolphinLibWii("AX", [
        Object(Matching, "revolution/AX/AX.c"),
        Object(Matching, "revolution/AX/AXAlloc.c"),
        Object(NonMatching, "revolution/AX/AXAux.c"),
        Object(Matching, "revolution/AX/AXCL.c"),
        Object(Matching, "revolution/AX/AXOut.c"),
        Object(Matching, "revolution/AX/AXSPB.c"),
        Object(Matching, "revolution/AX/AXVPB.c"),
        Object(Matching, "revolution/AX/AXProf.c"),
        Object(Matching, "revolution/AX/AXComp.c"),
        Object(Matching, "revolution/AX/DSPCode.c"),
    ]),
    DolphinLibWii("AXFX", [
        Object(Matching, "revolution/AXFX/AXFXReverbHi.c"),
        Object(Matching, "revolution/AXFX/AXFXReverbHiDpl2.c"),
        Object(Matching, "revolution/AXFX/AXFXReverbHiExp.c"),
        Object(Matching, "revolution/AXFX/AXFXReverbHiExpDpl2.c"),
        Object(Matching, "revolution/AXFX/AXFXReverbStd.c"),
        Object(Matching, "revolution/AXFX/AXFXReverbStdExp.c"),
        Object(Matching, "revolution/AXFX/AXFXHooks.c"),
    ]),
    DolphinLibWii("BTE", [
        Object(Matching, "revolution/BTE/gki_buffer.c"),
        Object(Matching, "revolution/BTE/gki_time.c"),
        Object(Matching, "revolution/BTE/gki_ppc.c"),
        Object(Matching, "revolution/BTE/hcisu_h2.c"),
        Object(Matching, "revolution/BTE/uusb_ppc.c"),
        Object(Matching, "revolution/BTE/bte_hcisu.c"),
        Object(Matching, "revolution/BTE/bte_init.c"),
        Object(Matching, "revolution/BTE/bte_logmsg.c"),
        Object(Matching, "revolution/BTE/bte_main.c"),
        Object(Matching, "revolution/BTE/btu_task1.c"),
    ]),
    DolphinLibGC("BTE", [
        Object(Matching, "revolution/BTE/bd.c"),
        Object(Matching, "revolution/BTE/bta_dm_cfg.c"),
        Object(Matching, "revolution/BTE/bta_hh_cfg.c"),
        Object(Matching, "revolution/BTE/bta_sys_cfg.c"),
        Object(Matching, "revolution/BTE/bta_sys_conn.c"),
        Object(Matching, "revolution/BTE/bta_sys_main.c"),
        Object(Matching, "revolution/BTE/ptim.c"),
        Object(Matching, "revolution/BTE/utl.c"),
        Object(Matching, "revolution/BTE/bta_dm_act.c"),
        Object(Matching, "revolution/BTE/bta_dm_api.c"),
        Object(Matching, "revolution/BTE/bta_dm_main.c"),
        Object(Matching, "revolution/BTE/bta_dm_pm.c"),
        Object(Matching, "revolution/BTE/bta_hh_act.c"),
        Object(Matching, "revolution/BTE/bta_hh_api.c"),
        Object(Matching, "revolution/BTE/bta_hh_main.c"),
        Object(Matching, "revolution/BTE/bta_hh_utils.c"),
        Object(Matching, "revolution/BTE/btm_acl.c"),
        Object(Matching, "revolution/BTE/btm_dev.c"),
        Object(Matching, "revolution/BTE/btm_devctl.c"),
        Object(Matching, "revolution/BTE/btm_discovery.c"),
        Object(Matching, "revolution/BTE/btm_inq.c"),
        Object(Matching, "revolution/BTE/btm_main.c"),
        Object(Matching, "revolution/BTE/btm_pm.c"),
        Object(Matching, "revolution/BTE/btm_sco.c"),
        Object(Matching, "revolution/BTE/btm_sec.c"),
        Object(Matching, "revolution/BTE/btu_hcif.c"),
        Object(Matching, "revolution/BTE/btu_init.c"),
        Object(Matching, "revolution/BTE/wbt_ext.c"),
        Object(Matching, "revolution/BTE/gap_api.c"),
        Object(Matching, "revolution/BTE/gap_conn.c"),
        Object(Matching, "revolution/BTE/gap_utils.c"),
        Object(Matching, "revolution/BTE/hcicmds.c"),
        Object(Matching, "revolution/BTE/hidd_api.c"),
        Object(Matching, "revolution/BTE/hidd_conn.c"),
        Object(Matching, "revolution/BTE/hidd_mgmt.c"),
        Object(Matching, "revolution/BTE/hidd_pm.c"),
        Object(Matching, "revolution/BTE/hidh_api.c"),
        Object(Matching, "revolution/BTE/hidh_conn.c"),
        Object(Matching, "revolution/BTE/l2c_api.c"),
        Object(Matching, "revolution/BTE/l2c_csm.c"),
        Object(Matching, "revolution/BTE/l2c_link.c"),
        Object(Matching, "revolution/BTE/l2c_main.c"),
        Object(Matching, "revolution/BTE/l2c_utils.c"),
        Object(Matching, "revolution/BTE/port_api.c"),
        Object(Matching, "revolution/BTE/port_rfc.c"),
        Object(Matching, "revolution/BTE/port_utils.c"),
        Object(Matching, "revolution/BTE/rfc_l2cap_if.c"),
        Object(Matching, "revolution/BTE/rfc_mx_fsm.c"),
        Object(Matching, "revolution/BTE/rfc_port_fsm.c"),
        Object(Matching, "revolution/BTE/rfc_port_if.c"),
        Object(Matching, "revolution/BTE/rfc_ts_frames.c"),
        Object(Matching, "revolution/BTE/rfc_utils.c"),
        Object(Matching, "revolution/BTE/sdp_api.c"),
        Object(Matching, "revolution/BTE/sdp_db.c"),
        Object(Matching, "revolution/BTE/sdp_discovery.c"),
        Object(Matching, "revolution/BTE/sdp_main.c"),
        Object(Matching, "revolution/BTE/sdp_server.c"),
        Object(Matching, "revolution/BTE/sdp_utils.c"),
    ], aligned=False),
    {
        "lib": "infinity",
        "mw_version": "Wii/1.7",
        "cflags": cflags_game,
        "progress_category": "game",
        "objects": [
            Object(NonMatching, "infinity/unk_008000.c"),
            Object(NonMatching, "infinity/main.c"),
        ],
    }
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
