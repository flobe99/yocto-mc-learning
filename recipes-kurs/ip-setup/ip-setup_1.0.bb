

SUMMARY = "setup ip devices with systemd units"
DESCRIPTION = "Copy network unit files to their folder"

LICENSE = "MIT"
LIC_FILES_CHKSUM ?= "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

inherit systemd

SRC_URI:append = " file://82-ethernet.network \
                "

FILES:${PN} += "${systemd_unitdir}/network/82-ethernet.network"

do_install:append() {
 install -d ${D}/${systemd_unitdir}/network
 install -m 0644 ${WORKDIR}/82-ethernet.network ${D}/${systemd_unitdir}/network
}
