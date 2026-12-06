#!/usr/bin/env python3
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parents[1]


def add_custom_arguments(parser):
    group = parser.add_mutually_exclusive_group(required=False)
    group.add_argument('-u', dest='ver', action='store_const', const='us',
            help="Set version to us.")


def apply(config, args):
    ver = args.ver or 'us'
    config['mapfile'] = str(PROJECT_ROOT / f'build/{ver}/banjotooie_decompressed.map')
    config['myimg'] = str(PROJECT_ROOT / f'build/{ver}/banjotooie_decompressed.z64')
    config['baseimg'] = str(PROJECT_ROOT / f'decompressed.{ver}.z64')
    config['makeflags'] = [f'VERSION={ver} -j8']
    config['source_directories'] = [str(PROJECT_ROOT / 'src'), str(PROJECT_ROOT / 'include')]
