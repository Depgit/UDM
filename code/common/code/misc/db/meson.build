

misc_db = '''
    5gsa-dbctl
'''.split()

foreach file : misc_db
    configure_file(
            input : file,
            output : file,
            configuration : conf_data)
endforeach
