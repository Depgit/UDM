

libdbi_sources = files('''
    ogs-dbi.h

    ogs-mongoc.h
    
    ogs-mongoc.c
    subscription.c
    session.c
    ims.c
    '''.split())

libmongoc_dep = dependency('libmongoc-1.0')

libdbi_inc = include_directories('.')

libdbi = library('ogsdbi',
    sources : libdbi_sources,
    version : libogslib_version,
    c_args : '-DOGS_DBI_COMPILATION',
    include_directories : [libdbi_inc, libinc],
    dependencies : [libproto_dep, libmongoc_dep],
    install : true)

libdbi_dep = declare_dependency(
    link_with : libdbi,
    include_directories : [libdbi_inc, libinc],
    dependencies : [libproto_dep, libmongoc_dep])
