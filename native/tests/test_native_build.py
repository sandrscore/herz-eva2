"""Run from the repository root with python3 -m unittest native.tests.test_native_build."""
import unittest

from tools.native_build import ARCHIVE_IDS, PACKET_WORDS, Unit


class ArchiveIds(unittest.TestCase):
    def test_archive_immediates(self):
        for name, tags in ARCHIVE_IDS.items():
            for tag in tags:
                with self.subTest(name=name, tag=tag):
                    inst = b"movl $%d, %%edx" if name == "func_0016C8D0" else b"orl $%d, %%edi"
                    self.assertIsNone(Unit.reject(name, inst % tag))
                    self.assertIsNotNone(Unit.reject("other", inst % tag))
                    self.assertIsNotNone(Unit.reject(name, b"movl %d, %%edi" % tag))
                    self.assertIsNotNone(Unit.reject(name, b"movl $1, %d" % tag))

    def test_reject_other_access_in_same_function(self):
        name = "hhObjectGetByID"
        for code in (b"orl $0x12000000, %edi", b"orl $0x11000000, %edx",
                     b"movl $0x11000000, %edi", b"movl 0x10000000, %eax"):
            self.assertIsNotNone(Unit.reject(name, b"orl $0x11000000, %edi\n" + code))


class PacketWords(unittest.TestCase):
    def test_immediate_data_only(self):
        for name, words in PACKET_WORDS.items():
            for word in words:
                with self.subTest(name=name, word=word):
                    store = b"movq $%d, 16(%%rbx)" % word
                    self.assertIsNone(Unit.reject(name, store))
                    self.assertIsNotNone(Unit.reject("HahiGModelDraw", store))
                    self.assertIsNotNone(Unit.reject(name, b"movl %d, %%eax" % word))
                    self.assertIsNotNone(Unit.reject(name, b"movl $1, %d" % word))
                    self.assertIsNotNone(Unit.reject(name, b"movl $%d, %d" % (word, word)))
                    self.assertIsNotNone(Unit.reject(name, store + b"\nmovl $4, 0x10003010"))

    def test_command_temporaries(self):
        self.assertIsNone(Unit.reject("func_00139280", b"orl $0x10000000, %edx"))
        self.assertIsNotNone(Unit.reject("func_00139280", b"movl $0x10000013, %eax"))
        self.assertIsNotNone(Unit.reject("hh_model_mesh_packet_create", b"movl $0x10000000, %eax"))
        self.assertIsNone(Unit.reject("hh_model_mesh_packet_create", b"movq $0x10000020, D_002A92D8(%rip)"))


if __name__ == "__main__":
    unittest.main()
