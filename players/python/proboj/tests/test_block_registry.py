import io
import unittest

from proboj.communication.blocks import MapBlock
from proboj.communication.block_registry import registry, UnknownBlock


class TestBlockRegistry(unittest.TestCase):
    def test_parse_known(self):
        reader = io.StringIO("MAP 5")
        block, lines = registry.parse_header(reader)
        self.assertEqual(lines, 5)
        self.assertTrue(isinstance(block, MapBlock))

    def test_parse_unknown(self):
        reader = io.StringIO("MAPX 5")

        with self.assertWarns(UserWarning):
            block, lines = registry.parse_header(reader)

        self.assertEqual(lines, 5)
        self.assertTrue(isinstance(block, UnknownBlock))

    def test_read(self):
        reader = io.StringIO("VISIBLE_POINTS 3\n1 1\n2 2\n3 3")

        registry.read_block(reader)
        self.assertEqual(reader.read(), "")


class TestUnknownBlock(unittest.TestCase):
    def test_read(self):
        reader = io.StringIO("x\nx\nx\nthis line should not be read.")

        block = UnknownBlock()
        block.read(3, reader)

        self.assertEqual(reader.read(), "this line should not be read.")
