# Define the source file
license_watchdog_src = 'license_watchdog.c'

# Add the libraries you need to link against
curl_dep = dependency('libcurl', required: true)

# Use pkg-config to find libyaml
yaml_dep = dependency('yaml-0.1', required: true)

# Define the executable and link with necessary libraries
executable('LicWd', license_watchdog_src,
    dependencies : [curl_dep, yaml_dep],
    c_args : ['-g'],  # Optional: include debugging info
    build_by_default: true,
    install : true,  # Enable installation
    install_dir : join_paths(meson.source_root(), 'install', 'bin')
)


# If you want to display build information
message('\n'.join([
    '',
    '        Build directory:              ' + meson.current_build_dir(),
    '        Source directory:             ' + meson.current_source_dir(),
    '        Compiler:                     ' + meson.get_compiler('c').get_id(),
    '',
]))
