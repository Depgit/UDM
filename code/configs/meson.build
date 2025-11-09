

conf_data = configuration_data()

conf_data.set('bindir', bindir)
conf_data.set('sysconfdir', sysconfdir)
conf_data.set('libdir', libdir)
conf_data.set('localstatedir', localstatedir)

build_configs_dir = join_paths(c5g_build_dir, 'configs')
conf_data.set('build_configs_dir', build_configs_dir)

build_subprojects_freeDiameter_extensions_dir = join_paths(
        c5g_build_dir, 'subprojects', 'freeDiameter', 'extensions')
conf_data.set('build_subprojects_freeDiameter_extensions_dir',
        build_subprojects_freeDiameter_extensions_dir)

example_conf = '''
    sample.yaml
    310014.yaml
    csfb.yaml
    volte.yaml
    vonr.yaml
    slice.yaml
    srsenb.yaml
    non3gpp.yaml
'''.split()

foreach file : example_conf
    gen = configure_file(
            input : file + '.in',
            output : file,
            configuration : conf_data)
endforeach

subdir('5gsa')
subdir('systemd')
subdir('logrotate')
subdir('newsyslog')
