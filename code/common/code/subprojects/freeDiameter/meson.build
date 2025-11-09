
project('freediameter', 'c',
    version : '1.5.0',
    license : 'BSD-3-clause',
    meson_version : '>= 0.43.0',
    default_options : [
        'warning_level=1',
        'c_std=gnu89',
        'prefix=/usr',
    ],
)

freeDiameter_version = meson.project_version()
freeDiameter_soversion = '7'

prefix = get_option('prefix')
bindir = join_paths(prefix, get_option('bindir'))
libdir = join_paths(prefix, get_option('libdir'))
sysconfdir = join_paths(prefix, get_option('sysconfdir'))
localstatedir = join_paths(prefix, get_option('localstatedir'))

cc = meson.get_compiler('c')
host_system = host_machine.system()

flex = find_program('flex')
bison = find_program('bison')

# Compiler flags
if cc.get_id() == 'gcc' or cc.get_id() == 'clang'
    possible_cc_flags = [
        '-Werror',

        '-Wno-unused-variable',
        '-Wno-unused-but-set-variable',
        '-Wno-maybe-uninitialized',
        '-Wno-format-truncation',
        '-Wno-stringop-truncation',
    ]
else
    possible_cc_flags = []
endif

add_project_arguments(
    cc.get_supported_arguments(possible_cc_flags),
    language : 'c')

freeDiameter_includes = include_directories('''
    include
    .
'''.split())

subdir('include/freeDiameter')
subdir('libfdproto')
subdir('libfdcore')
subdir('extensions')
