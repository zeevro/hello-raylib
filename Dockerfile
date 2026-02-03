FROM archlinux:base-devel
RUN --mount=type=cache,target=/var/cache/pacman/pkg \
    --mount=type=cache,target=/var/lib/pacman/sync \
    pacman -Syu --noconfirm &&\
    pacman -S cmake emscripten git --noconfirm
ENV PATH=$PATH:/usr/lib/emscripten

WORKDIR /opt/work
RUN git clone https://github.com/raysan5/raylib.git -b 5.5 &&\
    cd raylib &&\
    emcmake cmake -B build -DPLATFORM=Web -DBUILD_EXAMPLES=no &&\
    emmake make -C build -j$(nproc) &&\
    emmake make -C build install

WORKDIR /opt/work/hello-raylib
COPY . .
RUN emcmake cmake -B build -DPLATFORM=Web &&\
    emmake make -C build -j$(nproc) &&\
    ln -sf hello-raylib.html build/index.html

EXPOSE 8000/tcp
ENTRYPOINT [ "python3", "-m", "http.server", "-d", "build" ]
