import io
import warnings
from typing import TextIO

from proboj.communication import ParseError
from proboj.world import World


class BlockRegistry:
    def __init__(self):
        self.blocks = {}

    def register(self, header: str):
        if not isinstance(header, str):
            raise ValueError("Block header should be a string.")

        def _wrapper(block_class):
            if header in self.blocks:
                raise ValueError(f"Block with header {header} is already registered.")
            self.blocks[header] = block_class
            return block_class

        return _wrapper

    def __getitem__(self, item: str) -> "Block":
        if not isinstance(item, str):
            raise ValueError("Block header should be a string.")

        if item not in self.blocks:
            warnings.warn(f"Unknown block type: {item}")
            return UnknownBlock()

        return self.blocks[item]()

    def parse_header(self, reader: TextIO) -> ("Block", int):
        header, lines = reader.readline().split()
        try:
            lines = int(lines)
        except ValueError as e:
            raise ParseError(f"Could not parse header from server: {e}")

        block = self[header]
        return block, lines

    def read_block(self, reader: TextIO) -> "Block | None":
        header = reader.readline()
        if header.strip() == ".":
            return None

        block, lines = self.parse_header(io.StringIO(header))
        block.read(lines, reader)
        return block


registry = BlockRegistry()


class Block:
    def read(self, lines: int, reader: TextIO):
        raise NotImplementedError

    def store(self, state: World):
        raise NotImplementedError


class UnknownBlock(Block):
    def read(self, lines: int, reader: TextIO):
        for _ in range(lines):
            reader.readline()

    def store(self, state: World):
        pass
