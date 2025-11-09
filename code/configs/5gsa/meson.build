

c5g_sysconfdir = join_paths(sysconfdir, '5gsa')
meson.add_install_script(python3_exe, '-c',
        mkdir_p.format(c5g_sysconfdir))

c5g_conf = '''
    udm.yaml
'''.split()

foreach file : c5g_conf
    gen = configure_file(
            input : file + '.in',
            output : file,
            configuration : conf_data)
    meson.add_install_script(python3_exe, '-c',
            install_conf.format(gen, c5g_sysconfdir))
endforeach

subdir('tls')
subdir('hnet')
