add_compile_options(
    -fwasm-exceptions
    -g
    -gsource-map
)

add_link_options(
    -fwasm-exceptions
    -profiling-funcs
    -g
    -gsource-map
)
