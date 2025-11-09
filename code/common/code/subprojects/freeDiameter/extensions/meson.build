
fd_ext_sources = ('''
    dbg_msg_dumps
    dict_rfc5777
    dict_mip6i 
    dict_nasreq
    dict_nas_mipv6 
    dict_dcca
'''.split())

foreach s : fd_ext_sources
    shared_module(s,
            sources : [files(join_paths(s, s+'.c'))],
            include_directories : freeDiameter_includes,
            dependencies : libfdcore_dep,
            name_prefix : '',
            name_suffix : 'fdx',
            install : true,
            install_dir : freeDiameter_extensionsdir)
endforeach

subdir('dict_dcca_3gpp')
subdir('acl_wl')
subdir('rt_redirect')
subdir('rt_default')
