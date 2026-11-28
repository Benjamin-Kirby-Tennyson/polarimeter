"""V3.3 assumed-installed kinematics and reviewed state corrections, no hardware."""
from dataclasses import FrozenInstanceError
import json
from pathlib import Path
import unittest
from polarimeter_design import V33Design
from polarimeter_rotation import simulated_demo
from tests.simulation_fixtures import Scenario
from firmware.tools.generate_traces import traces


class Stage7Tests(unittest.TestCase):
    def test_v33_mesh_sign_and_ratio_are_separate_from_electrical_sign(self):
        d=V33Design()
        self.assertEqual((d.driver_teeth,d.driven_teeth),(60,36))
        self.assertEqual(d.external_ratio,.6)
        self.assertAlmostEqual(d.qwp_counts(36000),21600)
        self.assertAlmostEqual(d.qwp_speed(480),-800)
        h,config,plan=simulated_demo()
        h.plant.step(.01,-.1)
        self.assertGreater(h.plant.qwp_mechanical_deg,0)
        self.assertLess(h.plant.sample(10000).count,0)
        self.assertEqual(config['calibration_id'],'9'*32)

    def test_reference_change_resets_velocity_window_and_dwell(self):
        s=Scenario();c=s.controller
        from polarimeter_controller import SimulatedReference
        c.establish_reference(SimulatedReference('7'*32,s.config['calibration_id'],0,0,-1))
        self.assertIsNone(c.feedback.velocity_deg_s)
        self.assertFalse(c._stationary())
        self.assertEqual(len(c._encoder_window),0)
        s.tick(heartbeat=False)
        self.assertFalse(c._stationary())
        for _ in range(4):s.tick(heartbeat=False)
        self.assertTrue(c._stationary())

    def test_combined_travel_feedback_requires_recommission_not_rezero(self):
        cases={t['name']:t for t in traces()}
        for name in ('combined-travel-feedback','combined-predicted-feedback','combined-feedback-predicted'):
            t=cases[name]
            self.assertEqual(t['steps'][-1]['expected']['state'],'FAULT')
            self.assertEqual(t['steps'][-1]['expected']['reference'],'')
            self.assertFalse([s for s in t['steps'] if 'reference' in s][-1]['accepted'])

    def test_whole_batch_classification_independent_of_fault_mutation(self):
        cases={t['name']:t for t in traces()}
        a,b=(cases[k]['steps'][-1]['expected'] for k in ('batch-snapshot-a','batch-snapshot-b'))
        self.assertEqual(a['faults'],['ID_CONFLICT','SEQUENCE_EXHAUSTED'])
        self.assertEqual(a['generation'],b['generation'])
        self.assertEqual(a['faults'],b['faults'])
        self.assertFalse(a['active'])

    def test_accepted_motion_record_is_frozen(self):
        s=Scenario();s.start()
        record=s.controller.motion_record
        self.assertEqual(record.request_id,s.controller.motion_request_id)
        with self.assertRaises(FrozenInstanceError):record.target_deg=100
        s.tick([s.message('STOP')])
        self.assertEqual(record.target_deg,90)

    def test_harmonic_sampling_condition_is_not_motor_speed_permission(self):
        fs=10
        self.assertGreater(4*(133.3333333333/60),fs/2)
        self.assertAlmostEqual(4*75/60,fs/2)
        self.assertLess(4*(30/360),fs/2)
        self.assertLess(4*(25/360),fs/2)
        self.assertEqual(Path('firmware/shared/motion-fixtures.json').exists(),True)
        data=json.loads(Path('firmware/shared/motion-fixtures.json').read_text())
        self.assertEqual(len(data),14)
        self.assertEqual(data[0]['terminal'],'COMPLETED')
