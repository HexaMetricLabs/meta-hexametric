from oeqa.runtime.case import OERuntimeTestCase
from oeqa.core.decorator.depends import OETestDepends
from oeqa.runtime.decorator.package import OEHasPackage


class HexametricTest(OERuntimeTestCase):
    """Runs the installed applications on the target."""

    @OETestDepends(['ssh.SSHTest.test_ssh'])
    @OEHasPackage(['hexametric-cli'])
    def test_cli(self):
        status, output = self.target.run(
            'hexametric-cli --shape square-bar --side 100 --length 2000 '
            '--material aluminium --grade 6061')
        self.assertEqual(status, 0, msg=output)
        self.assertRegex(output, r'(?m)^Mass +54 kg$')

    @OETestDepends(['ssh.SSHTest.test_ssh'])
    @OEHasPackage(['hexametric-gui'])
    def test_gui(self):
        # The GUI keeps running, so timeout stops it after it has loaded
        _, output = self.target.run(
            'QT_QPA_PLATFORM=offscreen QT_QUICK_BACKEND=software timeout 10 hexametric-gui 2>&1')
        self.assertIn('qml: Ready', output)
