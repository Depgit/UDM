

libudm_sources = files('''
    context.c
    event.c

    namf-handler.c
    namf-build.c

    nnrf-handler.c
    nudm-handler.c

    nudr-build.c
    nudr-handler.c
    ue-sm.c
    sess-sm.c

    sbi-path.c
    udm-sm.c
    license_check.c

    init.c
'''.split())

libudm = static_library('udm',
    sources : libudm_sources,
    dependencies : libsbi_dep,
    install : false)

libudm_dep = declare_dependency(
    link_with : libudm,
    dependencies : libsbi_dep)

udm_sources = files('''
    app.c
    ../main.c
'''.split())

executable('5gsa-udmd',
    sources : udm_sources,
    c_args : '-DDEFAULT_CONFIG_FILENAME="@0@/udm.yaml"'.format(c5g_sysconfdir),
    include_directories : srcinc,
    dependencies : libudm_dep,
    install_rpath : libdir,
    install : true)
