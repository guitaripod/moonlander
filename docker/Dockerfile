FROM debian:bookworm-slim
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc-arm-none-eabi libnewlib-arm-none-eabi binutils-arm-none-eabi make git python3 python3-pip python3-venv ca-certificates dfu-util \
 && rm -rf /var/lib/apt/lists/*
COPY requirements.txt /tmp/requirements.txt
RUN python3 -m venv /opt/qmk \
 && /opt/qmk/bin/pip install --no-cache-dir qmk -r /tmp/requirements.txt \
 && rm /tmp/requirements.txt
ENV PATH=/opt/qmk/bin:$PATH
