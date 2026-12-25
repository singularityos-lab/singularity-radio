project('singularity-radio', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-radio"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gtk_dep      = dependency('sit-1')
  gee_dep      = dependency('gee-0.8')
  soup_dep     = dependency('libsoup-3.0')
  json_dep     = dependency('json-glib-1.0')
  gst_dep      = dependency('gstreamer-1.0')
  gst_audio    = dependency('gstreamer-audio-1.0')
  math_dep     = meson.get_compiler('c').find_library('m')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  core_sources = files('legacy/src/station.vala', 'legacy/src/library.vala', 'legacy/src/directory.vala', 'legacy/src/history.vala', 'legacy/src/sleep_timer.vala', 'legacy/src/alarm.vala')

  executable('singularity-radio',
    core_sources + files('legacy/src/player.vala', 'legacy/src/mpris.vala', 'legacy/src/art.vala', 'legacy/src/alarm_service.vala', 'legacy/src/window.vala', 'legacy/src/agent_intents.vala', 'legacy/src/app.vala'),
    dependencies: [gtk_dep, gee_dep, soup_dep, json_dep, gst_dep, gst_audio, math_dep, libsingularity_dep],
    install: true
  )

  shared_module('singularity-radio-widget',
    files('legacy/favorites_widget.vala'),
    dependencies: [gtk_dep, gee_dep, json_dep, libsingularity_dep],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )

  radio_test = executable('radio-test',
    core_sources + files('legacy/radio_test.vala'),
    dependencies: [gee_dep, soup_dep, json_dep, dependency('gio-2.0')],
  )
  test('radio', radio_test, env: [
    'RADIO_FIXTURES=' + meson.current_source_dir() / 'radio' / 'tests' / 'fixtures',
    'TMPDIR=' + meson.current_build_dir(),
  ])
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-radio', check: true)
  custom_target('singularity-radio',
    output: 'singularity-radio',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-radio',
              '--backend', 'llvm', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-radio',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

foundation_widget = get_option('foundation_widget')

if not get_option('legacy_vala') and foundation_widget == ''
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'widget', check: true)
  widget_bundle = custom_target('widget-bundle',
    output: 'widget-bundle',
    command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'widget',
              '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
    build_always_stale: true
  )
  custom_target('widget-module',
    input: widget_bundle,
    output: 'libsingularity-radio-widget.so',
    command: ['cp', '@INPUT@' / 'lib' / 'libsingularity_radio_widget.so', '@OUTPUT@'],
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
elif not get_option('legacy_vala')
  install_data(foundation_widget,
    rename: 'libsingularity-radio-widget.so',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
endif

install_data('widget/dev.sinty.radio.favorites.widget',
  install_dir: get_option('datadir') / 'singularity' / 'widgets'
)

install_data('data/dev.sinty.radio.desktop',
  install_dir: get_option('datadir') / 'applications'
)

install_data('data/dev.sinty.radio.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)

install_data('data/dev.sinty.radio.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)

service_conf = configuration_data()
service_conf.set('bindir', get_option('prefix') / get_option('bindir'))
configure_file(
  input: 'data/dev.sinty.radio.service.in',
  output: 'dev.sinty.radio.service',
  configuration: service_conf,
  install: true,
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_data('data/icons/dev.sinty.radio.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.radio.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
      'data/icons/iride/layers/011.svg',
      'data/icons/iride/layers/012.svg',
      'data/icons/iride/layers/013.svg',
      'data/icons/iride/layers/014.svg',
      'data/icons/iride/layers/015.svg',
      'data/icons/iride/layers/016.svg',
      'data/icons/iride/layers/017.svg',
      'data/icons/iride/layers/018.svg',
      'data/icons/iride/layers/019.svg',
      'data/icons/iride/layers/020.svg',
      'data/icons/iride/layers/021.svg',
      'data/icons/iride/layers/022.svg',
      'data/icons/iride/layers/023.svg',
      'data/icons/iride/layers/024.svg',
      'data/icons/iride/layers/025.svg',
      'data/icons/iride/layers/026.svg',
      'data/icons/iride/layers/027.svg',
      'data/icons/iride/layers/028.svg',
      'data/icons/iride/layers/029.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
