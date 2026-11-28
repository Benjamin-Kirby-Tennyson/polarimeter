"""V3.3 ASSUMED_INSTALLED_SIMULATION geometry, not physical verification.

Source: dated ChatGPT archive-inspection handoff in GitHub issue #1. Original
archive is private and was not independently opened on this Pi.
"""
from dataclasses import dataclass


@dataclass(frozen=True)
class V33Design:
    label: str = 'ASSUMED_INSTALLED_SIMULATION'
    driver_teeth: int = 60
    driven_teeth: int = 36
    module_mm: float = 1.5
    pressure_deg: float = 20
    face_mm: float = 8
    center_mm: float = 72
    driver_axis_mm: float = 56
    qwp_axis_mm: float = 40
    external_mesh_sign: int = -1

    @property
    def external_ratio(self):
        return self.driven_teeth/self.driver_teeth

    def qwp_counts(self, decoded_gearbox_output_counts):
        return decoded_gearbox_output_counts*self.external_ratio

    def qwp_speed(self, gearbox_speed):
        return self.external_mesh_sign*gearbox_speed/self.external_ratio
