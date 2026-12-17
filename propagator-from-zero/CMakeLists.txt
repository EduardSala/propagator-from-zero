# CMakeList.txt: progetto CMake per propagator-from-zero. Includere l'origine e definire
# qui la logica specifica del progetto.
#

# Aggiungere l'origine all'eseguibile di questo progetto.
add_executable (propagator-from-zero "propagator-from-zero.cpp" "propagator-from-zero.h" "vectors-prop.cpp" "propagator.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET propagator-from-zero PROPERTY CXX_STANDARD 20)
endif()

# TODO: Aggiungere i test e, se necessario, installare le destinazioni.
