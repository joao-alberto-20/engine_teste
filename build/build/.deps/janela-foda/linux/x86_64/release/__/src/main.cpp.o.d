{
    values = {
        "/usr/bin/g++",
        {
            "-m64",
            "-fvisibility=hidden",
            "-fvisibility-inlines-hidden",
            "-O3",
            "-isystem",
            "/home/nys/.xmake/packages/g/glad/v2.0.8/5d66a67545ba4017bd52cbc94eb75fed/include",
            "-DNDEBUG"
        }
    },
    depfiles_format = "gcc",
    files = {
        "../src/main.cpp"
    },
    depfiles = "main.o: ../src/main.cpp ../src/shader/compiler.h  ../src/shader/../config/config.h ../src/mesh/render.h\
"
}