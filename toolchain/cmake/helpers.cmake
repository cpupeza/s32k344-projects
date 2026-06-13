# add_embedded_executable(target source1 source2 ...)
# Produces: <target>.elf, <target>.bin, <target>.hex — and prints section sizes.
function(add_embedded_executable TARGET)
    add_executable(${TARGET}.elf ${ARGN})

    add_custom_command(TARGET ${TARGET}.elf POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary  $<TARGET_FILE:${TARGET}.elf> ${TARGET}.bin
        COMMAND ${CMAKE_OBJCOPY} -O ihex    $<TARGET_FILE:${TARGET}.elf> ${TARGET}.hex
        COMMAND ${CMAKE_SIZE}               $<TARGET_FILE:${TARGET}.elf>
        COMMENT "Generating ${TARGET}.bin / ${TARGET}.hex"
    )
endfunction()
