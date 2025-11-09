

systemd_conf_in = '''
    5gsa-mmed.service
    5gsa-sgwcd.service
    5gsa-smfd.service
    5gsa-amfd.service
    5gsa-sgwud.service
    5gsa-upfd.service
    5gsa-hssd.service
    5gsa-pcrfd.service
    5gsa-nrfd.service
    5gsa-scpd.service
    5gsa-ausfd.service
    5gsa-udmd.service
    5gsa-pcfd.service
    5gsa-nssfd.service
    5gsa-bsfd.service
    5gsa-udrd.service
'''.split()

foreach file : systemd_conf_in
    configure_file(
            input : file + '.in',
            output : file,
            configuration : conf_data)
endforeach

systemd_conf = '''
    99-5gsa.netdev
    99-5gsa.network        
'''.split()

foreach file : systemd_conf
    configure_file(
            input : file,
            output : file,
            configuration : conf_data)
endforeach
