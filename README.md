# Wtf-is-a-working-cam

This repository main goal is to create a virtual camera where you can apply many effects to use it on teams or discord

Installation

`sudo pacman -S v4l2loopback-dkms linux-headers v4l2loopback-utils v4l-utils opencv`

In order to setup the Virtual Camera you need to run this command

`sudo modprobe v4l2loopback devices=1 video_nr=2 card_label="VirtualCam" exclusive_caps=1`

---

**TW Epilespy**

This programm may contain some flashing light effects, use it at your own risks

![Video](Example.gif)

Every effect is currently restricted to a centered 100x100 pixel region of the
frame using an OpenCV image ROI. Pixels outside that region remain unchanged.
