fdproto_sources = files('''
    fdproto-internal.h
    dictionary.c
    dictionary_functions.c
    dispatch.c
    fifo.c
    init.c
    lists.c
    log.c
    messages.c
    ostr.c
    portability.c
    rt_data.c
    sessions.c
    utils.c
    version.c
'''.split())

libfdproto = library('fdproto',
    sources : [fdproto_sources],
    version : freeDiameter_version,
    soversion : freeDiameter_soversion,
    include_directories : freeDiameter_includes,
    dependencies : [threads, librt, libidn ],
    install : true)

libfdproto_dep = declare_dependency(
    link_with : libfdproto,
    include_directories : freeDiameter_includes,
    dependencies : [threads, librt, libidn ],
)
