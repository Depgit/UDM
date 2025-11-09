

libdiameter_gy_sources = files('''
    ogs-diameter-gy.h

    message.h

    dict.c
    message.c
'''.split())

libdiameter_gy_inc = include_directories('.')

libdiameter_gy = library('ogsdiameter-gy',
    sources : libdiameter_gy_sources,
    version : libogslib_version,
    c_args : libdiameter_common_cc_flags,
    include_directories : libdiameter_gy_inc,
    dependencies : libdiameter_common_dep,
    install : true)

libdiameter_gy_dep = declare_dependency(
    link_with : libdiameter_gy,
    include_directories : libdiameter_gy_inc,
    dependencies : libdiameter_common_dep)
