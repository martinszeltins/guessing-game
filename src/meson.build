guessinggame_sources = [
  'main.c',
  'guessinggame-application.c',
  'guessinggame-window.c',
  'word-repository.c',
  'static-word-repository.c',
  'game-engine.c',
  'game-controller.c',
]

guessinggame_deps = [
  dependency('gtk4'),
  dependency('libadwaita-1', version: '>= 1.4'),
]

guessinggame_sources += gnome.compile_resources('guessinggame-resources',
  'guessinggame.gresource.xml',
  c_name: 'guessinggame'
)

executable('guessinggame', guessinggame_sources,
  dependencies: guessinggame_deps,
       install: true,
)
