"""Report conservative assembly attribution for verified code-bearing spans."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import re

from link_enginera import MODULES
from rdh import Image, ROOT, TARGET
from verify_control import CODE, C_CODE_PATCHES, C_FRAME_SLOT_PATCHES, C_PADDING_SYMBOLS


# Native clear primitives and their overlap with already-guarded instructions.
RENDER_CLEAR_BYTE_SEQUENCE = bytes.fromhex(
    "83f904730df6c1017401aad1e9f366abeb2bf7c7010000007402aa49f7c702000000740566ab83e9"
    "0289cbc1e902f3abf6c302740266abf6c3017401aa")
RENDER_INLINE_CONTRACTS = {
    'preparemirror': {
        'pragma_sha': '4b305c0a4c00f96dae0199028683e8a11584274bf224b8c7e2195cab7e1689e0',
        'guard_sha': 'ccde32d34a2e83e090da25fb4b3f91c1b6bfe239cad0900cc65df1da783ed5ac',
        'payload_sha': '1d65e84f11099662975fdc892ed5827bec3e558a437234aa90cd5912bc8038dc',
        'guards': ((3, 19), (67, 76), (78, 92), (97, 104), (113, 121), (127, 135), (147, 162), (164, 172), (191, 203), (216, 221)),
        'inline': ((123, b'\xf7\xea\xf7\xf9'), (168, b'\xf7\xea\xf7\xf9')),
        'helpers': ('scale',),
        'calls': (3,),
    },
    'raytrace': {
        'pragma_sha': 'c0ff28abb560173ec0cdca61f815515c57292347b1c96bffa9e867b4a6697724',
        'guard_sha': '1c536bc8cdb1bbba1456d848224eedbd5ee243bc07be5d2de1677664a11b9bbd',
        'payload_sha': '4bc1cc38823288de23c1fae461313f2e4b818cde12c5bd66c84c0519e93400ba',
        'guards': ((3, 15), (24, 46), (55, 139), (141, 161), (165, 243), (245, 249), (256, 265), (267, 296), (299, 309), (323, 331), (341, 377), (380, 394), (404, 432), (454, 524)),
        'inline': ((313, b'\xf7\xea\xf7\xf9'), (331, b'\xf7\xea\xf7\xf9'), (390, b'\x85\xc0y\x02\xf7\xd8'), (408, b'\x85\xc0y\x02\xf7\xd8'), (428, b'\x85\xc0y\x02\xf7\xd8'), (444, b'\x85\xc0y\x02\xf7\xd8')),
        'helpers': ('scale', 'klabs'),
        'calls': (3, 5),
    },
    'lintersect': {
        'pragma_sha': '7c833ea3823e6a5f452dfbd568fc2367d0926658585fbf92c05ca08cccf2f231',
        'guard_sha': '579f71cae178874ed7dc88298467e9bcaa42fb99ee98ca1eff1ebaed3edfd136',
        'payload_sha': '4df6d089af4df63883f9af6cb7078b591dc8fc9661468fe324b1d895bd1933b1',
        'guards': ((6, 14), (32, 40), (42, 80), (82, 90), (105, 114), (144, 152), (154, 160), (166, 170), (179, 203), (225, 261), (281, 288)),
        'inline': ((203, b'\x89\xc2\xc1\xfa\x08\xc1\xe0\x18\xf7\xfb'), (219, b'\xf7\xea\x0f\xac\xd0\x18'), (237, b'\xf7\xea\x0f\xac\xd0\x18'), (263, b'\xf7\xea\x0f\xac\xd0\x18')),
        'helpers': ('divscale24', 'mulscale24'),
        'calls': (2, 4),
    },
    'rintersect': {
        'pragma_sha': 'a111e05eda9f2457e3fcac0df5385c3b1ca3b8ee95b44998d4c850dd67374552',
        'guard_sha': '43d542a216df5e049452d4aa49c3d665798fa0966024b10527ecf4dbbbf1a5fb',
        'payload_sha': '290d1c03709b1dfd0f6115d40c0e9296834e9614b937107c31770860adb8ec26',
        'guards': ((3, 23), (29, 99), (103, 113), (119, 179), (181, 193), (195, 227), (238, 251)),
        'inline': ((171, b'\x89\xc2\xc1\xfa\x10\xc1\xe0\x10\xf7\xfb'), (187, b'\xf7\xea\x0f\xac\xd0\x10'), (207, b'\xf7\xea\x0f\xac\xd0\x10'), (227, b'\xf7\xea\x0f\xac\xd0\x10')),
        'helpers': ('divscale16', 'mulscale16'),
        'calls': (2, 4),
    },

    'keepaway': {
        'pragma_sha': 'd047b15beefd8dc817c04badede76af1d3666a924d2f5ce723f7711a78973df8',
        'guard_sha': 'b480a88b5e7695f4a07ab8862bb285f18125ecad473bb20e4884aa43c80c0a4c',
        'payload_sha': 'ffbbe1de670d20d7a6ad8ccd6d6331922918b149b7b6a11a93a15df7e6bebc20',
        'guards': ((24, 44), (70, 78), (107, 117), (124, 132), (139, 170)),
        'inline': ((60, b'\x01\xdb\x19\xc09\xd8\x14\x00'), (74, b'\x01\xdb\x19\xc09\xd8\x14\x00'), (87, b'\x85\xc0y\x02\xf7\xd8'), (99, b'\x85\xc0y\x02\xf7\xd8')),
        'helpers': ('ksgn', 'klabs'),
        'calls': (3, 3),
    },

    'rotatepoint': {
        'pragma_sha': 'd45d408722c042f4918d6e9540047005ad45751e64c6dc72d5f32aaf85054387',
        'guard_sha': '1e4ced7f1bd3800addbf322f7f8a4f5e9e936f1d89834c2e234d3847fcd11820',
        'payload_sha': '41ba3cb65bc51fc1dc0acc984829b3ae403837d1a41ec8ab92e55ea7b6775906',
        'guards': ((153, 161),),
        'inline': ((86, b'\xf7\xea\x89\xc3\x89\xf0\x89\xd6\xf7\xef\x01\xd8\x11\xf2\x0f\xac\xd0\x0e'), (127, b'\xf7\xea\x89\xc3\x89\xf0\x89\xd6\xf7\xef\x01\xd8\x11\xf2\x0f\xac\xd0\x0e')),
        'helpers': ('dmulscale14',),
        'calls': (3,),
    },

    'initengine': {
        'pragma_sha': '591aed9c689da9c1728fa3953f9eea345a64519d3a65bf32c7ff7eeaaf9d2559',
        'guard_sha': 'c124eb433fbd78eefc465d370236f7dfa1dcc15c702c7fa53d9edda9a0b62d53',
        'payload_sha': '9e0c0e302926d355ea3e43c53eeb0ebbdb77e089fc97bde25cfaf00ca9cf326f',
        'guards': ((13, 36), (38, 46), (66, 78), (80, 91), (101, 117), (124, 158), (163, 172), (181, 196), (203, 219), (257, 264), (290, 358)),
        'inline': ((233, b'\xf3\xab'), (245, b'\xf3\xab'), (257, b'\xf3\xab'), (271, b'\xf3\xab')),
        'helpers': ('clearbuf',),
        'calls': (5,),
    },

    'clearview': {
        'pragma_sha': '8cddd42e9ab303c5984da1f446b93d91b971f717970589e534998e42c9b05543',
        'guard_sha': '425136ffa13310b4ab0051f6f6d9ebd74070220e6dbd6d527b435f3336fce263',
        'payload_sha': 'aa246c1e3056cdb603f5b02e57e2443835a125c15de22a5faf4698581391ccf4',
        'guards': ((5, 11), (21, 41), (78, 90), (102, 385)),
        'inline': ((0x7b, RENDER_CLEAR_BYTE_SEQUENCE), (0xc3, RENDER_CLEAR_BYTE_SEQUENCE), (0x139, RENDER_CLEAR_BYTE_SEQUENCE),),
        'calls': (3, 0),
        'helpers': ('clearbufbyte', 'clearbuf'),
    },
    'clearallviews': {
        'pragma_sha': '8cddd42e9ab303c5984da1f446b93d91b971f717970589e534998e42c9b05543',
        'guard_sha': '23c7a40908cd339426d18dd97e83066f3c7de23173688071c90a09c0dc0c281b',
        'payload_sha': '9c589b947b11e498a20f1c50b40f5a3dfcb0f713123d652b0cd67c504efbefc5',
        'guards': ((4, 22), (43, 45), (48, 221)),
        'inline': ((0x59, RENDER_CLEAR_BYTE_SEQUENCE), (0xb3, bytes.fromhex("f3ab")),),
        'calls': (1, 2),
        'helpers': ('clearbufbyte', 'clearbuf'),
    },
    'setview': {
        'pragma_sha': 'f58431770de94e52497c17b5c3ed017807b49738be0bbb61a363fc24870a4bcb',
        'guard_sha': 'e0e19b56ad5068993962d1b12c4f7030c427c23deae2b8801ac62b3c86fbfe38',
        'payload_sha': '31cecb62218688f72404e9aa2fb04ed1a36f5fca9241d9245b6d082372ea8523',
        'guards': ((187, 303), (317, 356)),
        'inline': ((0x61, bytes.fromhex("31c0f7fb")), (0x192, bytes.fromhex("31c0f7fb")), (0x98, bytes.fromhex("89c2c1fa10c1e010f7fb")), (0x1b6, bytes.fromhex("89c2c1fa10c1e010f7fb")),),
        'helpers': ('divscale32', 'divscale16'),
        'calls': (2, 2),
    },
    'setaspect': {
        'pragma_sha': '1c765a5b24e6b0d81027a3332c987932b7732ca7bc17eaa1516871573e03e2c7',
        'guard_sha': '2e38e77b22c314a449e91fafed92a43826ac6aa403ae6a8acb6cf58239fbaf5d',
        'payload_sha': 'd864a3fc6a869633dcd1bc990f2a188695242d452fe75af001216e7271ebcaf2',
        'guards': (),
        'inline': ((0x10, bytes.fromhex("31c0f7fb")), (0x26, bytes.fromhex("31c0f7fb")), (0x3f, bytes.fromhex("f7eaf7f9")), (0x59, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('divscale32', 'scale'),
        'calls': (2, 2),
    },
    'getceilzofslope': {
        'pragma_sha': '5f6b98e5da5187930c7daabfc8c6988c95f10c96602e5133a48a08e2814dbe3d',
        'guard_sha': 'c7358ba583b6fcca8e1439e93f931eec16612e794ca77c3386844539e9894e46',
        'payload_sha': 'b1cdd432fbecebadd7d1fde2a606db0c9801f48f52e6354663480ea3ccbe3a74',
        'guards': ((36, 47), (68, 85), (101, 110), (203, 227)),
        'inline': ((0x67, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")), (0xb9, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd003")), (0xd7, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('nsqrtasm', 'scale', 'dmulscale3'),
        'calls': (1, 1, 1),
    },
    'getflorzofslope': {
        'pragma_sha': '5f6b98e5da5187930c7daabfc8c6988c95f10c96602e5133a48a08e2814dbe3d',
        'guard_sha': '70ba7e44ae717f4bf24a17cfd115fa41c6a82d71f3365a0b19e2a9ee2096df44',
        'payload_sha': '13d230287f81fb4d44946f68f0ab6c3e257ff6dee257edf0bf98b58fd11c7b70',
        'guards': ((28, 50), (71, 88), (104, 113), (160, 169), (206, 233)),
        'inline': ((0x6a, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")), (0xbc, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd003")), (0xda, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('nsqrtasm', 'scale', 'dmulscale3'),
        'calls': (1, 1, 1),
    },
    'getzsofslope': {
        'pragma_sha': '5f6b98e5da5187930c7daabfc8c6988c95f10c96602e5133a48a08e2814dbe3d',
        'guard_sha': 'bc96b9746293364495e451c7fe990874aea5730b868af724715c3b74cd1767c9',
        'payload_sha': 'ff4cc77942977d13291004c998092ca0ad0084ae452ae28cbeb954c88d9c83f8',
        'guards': ((11, 21), (63, 73), (99, 125), (175, 213), (228, 243), (252, 287), (289, 294)),
        'inline': ((0x7d, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")), (0xcf, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd003")), (0xf8, bytes.fromhex("f7eaf7f9")), (0x117, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('nsqrtasm', 'scale', 'dmulscale3'),
        'calls': (1, 2, 1),
    },
    'alignceilslope': {
        'pragma_sha': 'c82b2425c041c8fa4255a40ce274f2a057d1cc1b2f10f2b1208fcd06f5dca56a',
        'guard_sha': 'f0a91804bf042bc45ab246c0838cf12cbf165b424e731cfad65b9c8ee437eb51',
        'payload_sha': '83db609f4b9e44035a9d1a3b38a52fc2f697d604562e87b927c0241e9f94a40b',
        'guards': ((51, 74), (77, 92), (95, 118), (173, 186), (205, 216)),
        'inline': ((0x76, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")), (0xb6, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('nsqrtasm', 'scale'),
        'calls': (1, 1),
    },
    'alignflorslope': {
        'pragma_sha': 'c82b2425c041c8fa4255a40ce274f2a057d1cc1b2f10f2b1208fcd06f5dca56a',
        'guard_sha': '1198b4229244ff0c2977700ffddef8ce5c0ed243389884062bdbf346d12d55b8',
        'payload_sha': 'fdd54b2ab86d86aa80dd36d8370334fe54aca665681d063f80c75c077fb20265',
        'guards': ((51, 74), (77, 92), (95, 115), (170, 183), (193, 219)),
        'inline': ((0x73, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")), (0xb3, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('nsqrtasm', 'scale'),
        'calls': (1, 1),
    },
    'getangle': {
        'pragma_sha': 'b122c6795f3a92def3b67b73a23fc08cc87dc94dd607388ee5c079f56545db74',
        'guard_sha': '760f74cbb1317c43833e3b8868dd60d2e2260a9b770deed7bbf6b41dd7e6a4c9',
        'payload_sha': 'cd6610c69687f4a9f1015519a4a9d2514e6855820569da318edf39d52ef02863',
        'guards': ((9, 49), (51, 74), (76, 105), (111, 122), (125, 137), (157, 166), (172, 185), (187, 222), (242, 254), (256, 276)),
        'inline': ((0x8b, bytes.fromhex("85c07902f7d8")), (0x95, bytes.fromhex("85c07902f7d8")), (0xa8, bytes.fromhex("f7eaf7f9")), (0xe0, bytes.fromhex("f7eaf7f9")),),
        'helpers': ('klabs', 'scale'),
        'calls': (2, 2),
    },
    'ksqrt': {
        'pragma_sha': '9adea68595c223e02f87e0ca29826b53ea0e3c712153478d57f8c5545601b0a5',
        'guard_sha': '2e38e77b22c314a449e91fafed92a43826ac6aa403ae6a8acb6cf58239fbaf5d',
        'payload_sha': 'c70668c47cd7d045169812e6a7da75c81ce8404130370a0691279f8e2fe21a15',
        'guards': (),
        'inline': ((0x2, bytes.fromhex("a9000000ff89c3750dc1eb0c668b0c5d28861300eb0bc1eb18668b0c5d28a61300d3e888e9668b0445a8d41300d3e8")),),
        'helpers': ('nsqrtasm',),
        'calls': (1,),
    },
    'initksqrt': {
        'pragma_sha': '791b489e210aac01c922ab5eea2c52f7e2b27ee5b7597a3ac0682f9b6ec2690b',
        'guard_sha': '2ce6464cdbe9c71a1e8dd9bb0e8308f70e132760a04d794d41f585d7bd32a90f',
        'payload_sha': 'bd6d437a11498feb49118aef5b4a1cb2c11413633737fcafad010e8cd587fb95',
        'guards': ((17, 21), (161, 169)),
        'inline': ((0x24, bytes.fromhex("b800000040bb0000002039c17c0529c18d049829d8d1e8c1eb0275ee39c183d8ffd1e8")),),
        'helpers': ('msqrtasm',),
        'calls': (1,),
    },
    'drawmasks': {
        'pragma_sha': '80c89307c568048c875ae96933c129e452e2f94e93a38587924421c32143a437',
        'guard_sha': '135e8ac90c79b29e8443fcd33833dc67f0a2f4adcee51e5fbfad2ebc1fdb5272',
        'payload_sha': '581696ad3dc07a27e7deef8973ee7228ff0f9838f1f133ce5704129f7fb2deba',
        'guards': ((5, 14), (19, 63), (67, 134), (209, 219), (266, 1703)),
        'inline': ((0xb5, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd006")), (0xe9, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd006")), (0x106, bytes.fromhex("f7eaf7f9")), (0x3e9, bytes.fromhex("85c07902f7d8")), (0x41a, bytes.fromhex("85c07902f7d8")), (0x435, bytes.fromhex("85c07902f7d8")),),
        'helpers': ('dmulscale6', 'scale', 'klabs'),
        'calls': (2, 1, 3),
    },
    'loadpics': {
        'pragma_sha': '591aed9c689da9c1728fa3953f9eea345a64519d3a65bf32c7ff7eeaaf9d2559',
        'guard_sha': '83a8ca0c74a264878bc361b5c59f5385babdc13be16a03ebe173bd2c40d15997',
        'payload_sha': '072e03e60776cd2a782225892a1341bebef9c4944f65c3630be555e2ee51e6b8',
        'guards': ((23, 46), (49, 75), (86, 175), (196, 206), (249, 262), (279, 807)),
        'inline': ((0xeb, bytes.fromhex("f3ab")),),
        'helpers': ('clearbuf',),
        'calls': (1,),
    },
    'cansee': {
        'pragma_sha': '939ad696e10b458d85cfad4118a5484ffb6d478b0da4414a34d7cbd92fd4b413',
        'guard_sha': '535de0978d22cf5367b0c2d3d74614d38cf09ad229e54be836a425d05a0ec8dc',
        'payload_sha': 'e93b4ad87f4602058f9d03aead693ed7d010f248d07caec5eb9b45a82d0dfcf5',
        'guards': ((23, 33), (41, 49), (62, 623)),
        'inline': ((0x15f, bytes.fromhex("89c2c1fa08c1e018f7fb")), (0x171, bytes.fromhex("f7ea0facd018")), (0x18b, bytes.fromhex("f7ea0facd018")), (0x19d, bytes.fromhex("f7ea0facd018")),),
        'helpers': ('divscale24', 'mulscale24'),
        'calls': (1, 3),
    },
    'wallfront': {
        'pragma_sha': '9ea1a6f083289bc37a9e40191df7be502c99c6084ebc1ce04dd47d8d1ea43fd2',
        'guard_sha': '8051cc32ea87183703ad25d8b64565a44f813045398958633bfe17ec43c19cb5',
        'payload_sha': 'b4b6b5a7ec523b2624921242b7a27ebe39105619bbd35376b564f3a8651bd71e',
        'guards': ((28, 38), (49, 69), (82, 92), (98, 115), (117, 125), (128, 136), (142, 150), (159, 167), (190, 202), (241, 249), (259, 273), (314, 366), (370, 378), (383, 391), (412, 426), (428, 437), (469, 477), (485, 505), (520, 528), (550, 561)),
        'inline': ((0xac, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")), (0xd9, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")), (0x124, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")), (0x18a, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")), (0x1b7, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")), (0x210, bytes.fromhex("f7ea89c389f089d6f7ef01d811f20facd002")),),
        'helpers': ('dmulscale2',),
        'calls': (6,),
    },
    'drawline256': {
        'pragma_sha': 'd8233e5a857f35570faf8689daf81a6008f6984d6c5165420ffbaf30f4ef61eb',
        'guard_sha': '486a860d2e21c61579944b89dd31206117b32430a576a172099d2573d45d5dfd',
        'payload_sha': 'e134d1f0381f250217d6646a5da5881dcc0a79cd789ff6352feac8c70168f166',
        'guards': ((2, 19), (25, 50), (52, 722), (733, 759), (763, 827), (839, 851), (862, 931), (934, 940)),
        'inline': ((0x76, bytes.fromhex("f7eaf7f9")), (0xc8, bytes.fromhex("f7eaf7f9")), (0xf4, bytes.fromhex("f7eaf7f9")), (0x1a4, bytes.fromhex("f7eaf7f9")), (0x1ef, bytes.fromhex("f7eaf7f9")), (0x217, bytes.fromhex("f7eaf7f9")), (0x262, bytes.fromhex("f7eaf7f9")), (0x292, bytes.fromhex("f7eaf7f9")), (0x137, bytes.fromhex("89c2c1fa14c1e00cf7fb")), (0x2ff, bytes.fromhex("89c2c1fa14c1e00cf7fb")), (0x151, bytes.fromhex("f7ea0facd00c")), (0x319, bytes.fromhex("f7ea0facd00c")), (0x108, bytes.fromhex("85c07902f7d8")), (0x112, bytes.fromhex("85c07902f7d8")), (0x2e3, bytes.fromhex("8807")), (0x39f, bytes.fromhex("8807")),),
        'helpers': ('scale', 'divscale12', 'mulscale12', 'klabs', 'drawpixel'),
        'calls': (8, 2, 2, 2, 2),
    },
    'fillpolygon': {
        'pragma_sha': 'e18aabdec7efd5230b9fe3f4219da96ed70f8b7367c5cc240a838b98b35ac614',
        'guard_sha': 'd4bbfaecf41147d81832c1b85ae25bbeff33ae2e6472803d963e38aa1a69a015',
        'payload_sha': 'a826c00986c12f59e3f19d7948949afda2aa33c1d48dfa99fe61664da4597c7f',
        'guards': ((11, 21), (22, 30), (34, 49), (63, 69), (79, 85), (89, 99), (123, 144), (156, 252), (255, 274), (277, 309), (311, 325), (329, 503), (507, 509), (542, 552), (558, 570), (573, 582), (588, 631), (635, 661), (668, 684), (686, 788), (793, 820), (826, 830), (835, 994), (997, 1053), (1059, 1064), (1068, 1127), (1132, 1140)),
        'inline': ((0x13d, bytes.fromhex("89c2c1fa14c1e00cf7fb")), (0x162, bytes.fromhex("f7ea0facd00c")), (0x1c1, bytes.fromhex("f7ea0facd00c")), (0x208, bytes.fromhex("f7ea0facd010")), (0x222, bytes.fromhex("f7ea0facd010")),),
        'helpers': ('divscale12', 'mulscale12', 'mulscale16'),
        'calls': (1, 2, 2),
    },
    'draw2dgrid': {
        'pragma_sha': '71ee4339ced2dba8c2b94de2aaf2ebeddcea3bf3131df07082e5ddd3918b532f',
        'guard_sha': '6d089759f2b3ad2e702bf9cab69675abe15132c9cabab1c0b6a7237127a9380e',
        'payload_sha': 'e5a021f4870dfb5d26320f2aa30c9db825af5169289cb4167e5c364f3891412f',
        'guards': ((2, 8), (9, 25), (51, 61), (69, 80), (86, 712)),
        'inline': ((0x29, bytes.fromhex("f7ea0facd00e")), (0x4a, bytes.fromhex("f7ea0facd00e")), (0x81, bytes.fromhex("f7ea0facd00e")), (0x99, bytes.fromhex("f7ea0facd00e")), (0x182, bytes.fromhex("f7ea0facd00e")), (0x19c, bytes.fromhex("f7ea0facd00e")), (0x138, bytes.fromhex("66ef")), (0x144, bytes.fromhex("ee")), (0x1f7, bytes.fromhex("ee")), (0x24d, bytes.fromhex("ee")),),
        'helpers': ('mulscale14', 'grid_out16', 'koutp'),
        'calls': (6, 1, 3),
    },
    'clippoly': {
        'pragma_sha': '205d1fa10b5283f7f0f8ff10c37eb3232840c6106162f964c40f08a3e84176a7',
        'guard_sha': 'a53dececc3aeaf4d7c99b8ab6c7052e0fc61b9717ceb9510fbc0422f6a34e693',
        'payload_sha': '014bade00fc909bbbcd0a301685fbab750ebfadef8fa126b865d1e8b8c896bf4',
        'guards': ((4, 15), (28, 44), (49, 89), (96, 3773)),
        'inline': ((0x283, bytes.fromhex("f7eaf7f9")), (0x2c2, bytes.fromhex("f7eaf7f9")), (0x61f, bytes.fromhex("f7eaf7f9")), (0x65e, bytes.fromhex("f7eaf7f9")), (0x8e0, bytes.fromhex("f7eaf7f9")), (0x91f, bytes.fromhex("f7eaf7f9")), (0xc6c, bytes.fromhex("f7eaf7f9")), (0xcab, bytes.fromhex("f7eaf7f9")), (0x379, bytes.fromhex("85c07902f7d8")), (0x394, bytes.fromhex("85c07902f7d8")), (0x3c8, bytes.fromhex("85c07902f7d8")), (0x3f6, bytes.fromhex("85c07902f7d8")), (0x41d, bytes.fromhex("85c07902f7d8")), (0x438, bytes.fromhex("85c07902f7d8")), (0x461, bytes.fromhex("85c07902f7d8")), (0x48f, bytes.fromhex("85c07902f7d8")), (0x709, bytes.fromhex("85c07902f7d8")), (0x724, bytes.fromhex("85c07902f7d8")), (0x758, bytes.fromhex("85c07902f7d8")), (0x786, bytes.fromhex("85c07902f7d8")), (0x7ad, bytes.fromhex("85c07902f7d8")), (0x7c8, bytes.fromhex("85c07902f7d8")), (0x7f1, bytes.fromhex("85c07902f7d8")), (0x81f, bytes.fromhex("85c07902f7d8")), (0x9c4, bytes.fromhex("85c07902f7d8")), (0x9df, bytes.fromhex("85c07902f7d8")), (0xa13, bytes.fromhex("85c07902f7d8")), (0xa41, bytes.fromhex("85c07902f7d8")), (0xa68, bytes.fromhex("85c07902f7d8")), (0xa83, bytes.fromhex("85c07902f7d8")), (0xaac, bytes.fromhex("85c07902f7d8")), (0xada, bytes.fromhex("85c07902f7d8")), (0xd50, bytes.fromhex("85c07902f7d8")), (0xd6b, bytes.fromhex("85c07902f7d8")), (0xd9f, bytes.fromhex("85c07902f7d8")), (0xdcd, bytes.fromhex("85c07902f7d8")), (0xdf4, bytes.fromhex("85c07902f7d8")), (0xe0f, bytes.fromhex("85c07902f7d8")), (0xe38, bytes.fromhex("85c07902f7d8")), (0xe66, bytes.fromhex("85c07902f7d8")),),
        'helpers': ('scale', 'klabs'),
        'calls': (8, 32),
    },
}


def renderer_inline_bytes(name, text, payload, patches):
    """Pin primitive contracts and reclassify guarded inline bytes once."""
    spec = RENDER_INLINE_CONTRACTS[name]
    lines = re.findall(r'^#pragma\s+aux\s+[^\n]*',
                       text.replace("\\\n", " "), re.M)
    pragmas = [" ".join(line.split()) for line in lines if '"' in line]
    canonical = tuple((a, b, tuple(sorted(c.items())), tuple(sorted(d.items())),
                       tuple(sorted(e.items()))) for a, b, c, d, e in patches)
    calls = tuple(len(re.findall(r"\b" + helper + r"\s*\(", text))
                  for helper in spec["helpers"])
    if (sha256("\n".join(pragmas).encode()).hexdigest() != spec["pragma_sha"]
            or sha256(repr(canonical).encode()).hexdigest() != spec["guard_sha"]
            or sha256(payload).hexdigest() != spec["payload_sha"]
            or calls != spec["calls"]
            or re.search(r"\b(?:__asm|_asm)\b", text)
            or sum(b-a for a,b in spec["guards"]) != sum(len(p[1]) for p in patches)):
        raise ValueError("Renderer inline attribution no longer matches")
    total = overlap = 0
    for start, sequence in spec["inline"]:
        stop = start + len(sequence)
        if payload[start:stop] != sequence:
            raise ValueError("Renderer inline instructions changed")
        total += len(sequence)
        overlap += sum(max(0, min(stop, b)-max(start, a)) for a,b in spec["guards"])
    return total, overlap


def cache_copy_inline_bytes(text, payload, patches):
    """Verify the shared REP MOVSD and its existing guarded coverage."""
    pragmas = re.findall(r"#pragma\s+aux\s+[^;]*;", text)
    bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
    identity = (r'#pragma\s+aux\s+cache_copy_dwords\s*=\s*"rep movsd"\s*'
                r'parm\s*\[esi\]\s*\[edi\]\s*\[ecx\]\s*'
                r'modify\s+exact\s*\[ecx\s+esi\s+edi\]')
    sequence = bytes.fromhex("f3a5")
    if (bodies != ["rep movsd"] or not re.search(identity, text)
            or len(re.findall(r"\bcache_copy_dwords\s*\(", text)) != 3
            or len(payload) != 307 or payload[0xdb:0xdd] != sequence
            or payload.count(sequence) != 1):
        raise ValueError("Cache copy inline attribution no longer matches")
    occurrences = [(patch, offset) for patch in patches
                   for offset in range(len(patch[1]) - 1)
                   if patch[1][offset:offset + 2] == sequence]
    if len(occurrences) != 1:
        raise ValueError("Cache inline instruction is not uniquely guarded")
    patch, offset = occurrences[0]
    fields = list(patch[2].values()) + list(patch[4])
    if any(field < offset + 2 and offset < field + 4 for field in fields):
        raise ValueError("Cache inline instruction overlaps a relocation field")
    return len(sequence)



# Original allocache offsets, kept separate from both inline primitives.
ALLOCACHE_GUARD_RANGES = (
    (0x4, 0xd), (0x2e, 0x37), (0x3d, 0x45), (0x54, 0x76),
    (0x78, 0x84), (0x91, 0x9a), (0xc8, 0xd0), (0xd2, 0xe2),
    (0xe7, 0x120), (0x12c, 0x150), (0x153, 0x186), (0x188, 0x19c),
    (0x1a1, 0x1a9), (0x1af, 0x1e0), (0x1e2, 0x204),
    (0x243, 0x251), (0x256, 0x36f),
)
ALLOCACHE_INLINE = ((0x186, bytes.fromhex("f7ea")), (0x206, bytes.fromhex(
    "83f904730df6c1017401a4d1e9f366a5eb2bf7c7010000007402a449"
    "f7c702000000740566a583e90289cbc1e902f3a5f6c302740266a5f6c3017401a4")))


def cache_allocation_inline_bytes(text, payload, patches):
    """Pin primitive ABIs/opcodes and prove no guard covers their bytes.

    The normalized pragma fingerprint includes instructions, parameters,
    clobbers and the high-product return register. The guard fingerprint
    pins preimages, outputs and all relocation maps; changed guards require
    a fresh attribution audit rather than silently inflating C coverage.
    """
    lines = re.findall(r'^#pragma\s+aux\s+[^\n]*',
                       text.replace("\\\n", " "), re.M)
    inline = [" ".join(line.split()) for line in lines if '"' in line]
    pragma_digest = sha256("\n".join(inline).encode()).hexdigest()
    canonical = tuple((a, b, tuple(sorted(c.items())), tuple(sorted(d.items())),
                       tuple(sorted(e.items()))) for a, b, c, d, e in patches)
    patch_digest = sha256(repr(canonical).encode()).hexdigest()
    if (pragma_digest != "9883b0b602c45a3ca14001ff2b4d9373ca1049b3f063d3c9dbb1deb05aa93e2e"
            or patch_digest != "bd7a9daf016b8940992e6a1d1f0121992cfed2c170d4bfa15ea4ecf9850ab381"
            or re.search(r"\b(?:__asm|_asm)\b", text)
            or len(payload) != 879
            or any(len(re.findall(r"\b" + name + r"\s*\(", text)) != 2
                   for name in ("cache_copy_bytes", "cache_high_product"))):
        raise ValueError("Cache allocation inline source/guard identity changed")
    for start, sequence in ALLOCACHE_INLINE:
        if payload[start:start + len(sequence)] != sequence:
            raise ValueError("Cache allocation inline opcode/position changed")
    for (start, end), patch in zip(ALLOCACHE_GUARD_RANGES, patches):
        if len(patch[1]) != end - start or any(
                start < off + len(seq) and off < end
                for off, seq in ALLOCACHE_INLINE):
            raise ValueError("Cache allocation guard overlaps inline instructions")
        fields = list(patch[2].values()) + list(patch[4])
        mask = {i for off in fields for i in range(off, off + 4)}
        if any(payload[start + i] != value for i, value in enumerate(patch[1])
               if i not in mask):
            raise ValueError("Cache allocation guard position changed")
    return sum(len(sequence) for _, sequence in ALLOCACHE_INLINE)



CACHE_REPORT_GUARD_RANGES = ((5, 8), (15, 73), (81, 87), (102, 181), (187, 215))


def cache_report_inline_bytes(text, payload, patches):
    """Pin the text-mode BIOS instruction and its disjoint guard coverage."""
    pragmas = re.findall(r"#pragma\s+aux\s+[^;]*;", text)
    bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
    identity = (r'#pragma\s+aux\s+cache_text_mode\s*=\s*"int 0x10"\s*'
                r'parm\s*\[eax\]\s*modify\s+exact\s*\[eax\]')
    canonical = tuple((a, b, tuple(sorted(c.items())), tuple(sorted(d.items())),
                       tuple(sorted(e.items()))) for a, b, c, d, e in patches)
    if (bodies != ["int 0x10"] or not re.search(identity, text)
            or re.search(r"\b(?:__asm|_asm)\b", text)
            or len(re.findall(r"\bcache_text_mode\s*\(", text)) != 2
            or len(payload) != 215 or payload[13:15] != b"\xcd\x10"
            or payload.count(b"\xcd\x10") != 1
            or sha256(repr(canonical).encode()).hexdigest() !=
            "cf1b110c1dd9ea12002917e6f720fb817ae4dddb13cac6d848358b821b52d037"):
        raise ValueError("Cache report inline source/opcode/guard identity changed")
    # Pin full guard specifications before masking their linked operand bytes.
    # These ranges leave the two-byte interrupt outside guarded attribution.
    for (start, end), patch in zip(CACHE_REPORT_GUARD_RANGES, patches):
        if len(patch[1]) != end - start or (start < 15 and 13 < end):
            raise ValueError("Cache report guard overlaps BIOS instruction")
        fields = list(patch[2].values()) + list(patch[4])
        mask = {i for off in fields for i in range(off, off + 4)}
        if any(payload[start + i] != value for i, value in enumerate(patch[1])
               if i not in mask):
            raise ValueError("Cache report guard position changed")
    return 2


def report(executable):
    blob = executable.read_bytes()
    if sha256(blob).hexdigest() != TARGET:
        raise ValueError("Expected the pinned, exactly rebuilt RDH.EXE")

    image = Image(blob)
    verified_inline = 0
    assembly = 0
    compiler = 0
    patched = 0
    inline_uncertain = 0
    data = 0
    rows = []
    for name, address, size, _ in CODE:
        source = ROOT / "src" / f"{name}.c"
        if not source.exists():
            assembly += size
            continue
        text = source.read_text(encoding="utf-8")
        padding = sum(C_PADDING_SYMBOLS.get(name, {}).values())
        # This registered span is a string and alignment, entirely data.
        if name == "code_start":
            data += size
            continue
        data += padding
        embedded_data = 0
        if name == "mc_stack_metric":
            # The seven-way compiler dispatch table precedes the metric body.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x78c22, 0x78c31, 0x78c40, 0x78c66,
                              0x78c75, 0x78cd7, 0x78cee))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("MemCheck stack metric dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "animate_sprites":
            # Watcom places its seven-way switch table before the function.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x6bba, 0x6be6, 0x6be6, 0x6c25,
                              0x6cf1, 0x6c6d, 0x6cbf))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Sprite animation dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "ambient_loop_poll":
            # Six compiler-generated case offsets precede the function.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x41a2d, 0x41a32, 0x41a37, 0x41a3c, 0x41a2d, 0x41a32))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Ambient poll dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "animal_call_sound":
            # Four compiler-generated case offsets precede the function.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x42725, 0x4273f, 0x42759, 0x42773))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Animal call dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "player_step_sound":
            # Three four-way compiler dispatch tables precede the function.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x4242e, 0x42442, 0x42456, 0x4246a,
                              0x424b0, 0x424c4, 0x424d8, 0x424ec,
                              0x42523, 0x42534, 0x42545, 0x42556))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Player step dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name in ("configure_hunt_level", "randomize_hunt_population"):
            # Compiler-generated dispatch data precedes each restored body.
            targets = ((0x427d8, 0x427e7, 0x427f5, 0x42804, 0x42899,
                        0x428d4, 0x428d4, 0x4290c, 0x42940)
                       if name == "configure_hunt_level" else
                       (0x431b3, 0x431d7, 0x431fb, 0x4321f, 0x43243, 0x43263))
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Hunt loader/key dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "hunt_key_input":
            # Three five-way compiler dispatch tables precede the input body.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x43480, 0x43487, 0x43487, 0x4348e, 0x43495,
                              0x434cc, 0x434d3, 0x434d3, 0x434da, 0x434e1,
                              0x43518, 0x4351f, 0x4351f, 0x43526, 0x4352d))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Hunt key input dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "draw_menu_options":
            # Four compiler-generated state offsets precede the animation body.
            table = b"".join(target.to_bytes(4, "little") for target in
                             (0x16440, 0x164fe, 0x165a8, 0x166ab))
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Menu animation dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "menus":
            # Four compiler switch tables precede the menu dispatcher.
            targets = (0x16a6e, 0x16ad0, 0x16b19, 0x16b7f, 0x16bc6, 0x16c0b,
                       0x16d89, 0x16d89, 0x16d1c, 0x16d37, 0x16d54, 0x16d71,
                       0x16f08, 0x16f19, 0x16f25, 0x16f36,
                       0x17286, 0x17292, 0x1729e, 0x172aa, 0x172b6)
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            patch = C_CODE_PATCHES[name][0]
            raw = b"".join((target - (address - 0x10000)).to_bytes(4, "little")
                           for target in targets)
            if (blob[start:start + len(table)] != table
                    or len(patch[0]) != len(table) or patch[1] != raw
                    or patch[2] != {offset: offset for offset in range(0, 84, 4)}):
                raise ValueError("Menu dispatcher table attribution no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "script_parser":
            # 148 keyword cases and 34 startup-setting cases are C data.
            start = image.file_offset(address)
            table = blob[start:start + 728]
            targets = [int.from_bytes(table[offset:offset + 4], "little")
                       for offset in range(0, 728, 4)]
            if (sha256(table).hexdigest()
                    != "b42e27d7ee7fc278eada5b1a26a68e4c346417cc5ecf2fc4f106edc63b18c442"
                    or any(not 0xad94 <= target < 0xca5a for target in targets)):
                raise ValueError("Command parser dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "script_execute":
            # 145 opcode entries and five smaller switches are compiler data.
            start = image.file_offset(address)
            table = blob[start:start + 716]
            patch = C_CODE_PATCHES[name][0]
            raw = b"".join((int.from_bytes(table[offset:offset + 4], "little")
                            - (address - 0x10000)).to_bytes(4, "little")
                           for offset in range(0, 716, 4))
            targets = [int.from_bytes(table[offset:offset + 4], "little")
                       for offset in range(0, 716, 4)]
            if (sha256(table).hexdigest()
                    != "8732f8646d8910ad2e3d9586a238c1f31c0eaafc7b944637c918e350de8d8995"
                    or any(not 0xe3e8 <= target < 0x13b2a for target in targets)
                    or len(patch[0]) != 716 or patch[1] != raw
                    or patch[2] != {offset: offset for offset in range(0, 716, 4)}):
                raise ValueError("Runtime interpreter dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name in ("shoot_hunt_weapon", "display_hunt_weapon"):
            targets = ((0x298f0, 0x298f9, 0x298f9, 0x29903, 0x2990c)
                       if name == "shoot_hunt_weapon" else
                       (0x29980, 0x2998b, 0x29998, 0x299a8, 0x299b3))
            table = b"".join((target - 0x10000).to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Hunt weapon dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "edit_score_initials":
            targets = (
                0x44013, 0x44036, 0x44056, 0x44076, 0x44096,
            )
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Trophy dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "read_initial_key":
            targets = (
                0x44cc2, 0x44d2c, 0x44bea, 0x44cd4, 0x44cf6,
                0x44d50, 0x44d08, 0x44c32, 0x44c9e, 0x44cb0,
                0x44d73, 0x44d73, 0x44d73, 0x44d73, 0x44ba2,
                0x44ce5, 0x44bd8, 0x44bfc, 0x44c0e, 0x44c20,
                0x44c44, 0x44c56, 0x44c68, 0x44d73, 0x44d73,
                0x44d73, 0x44d73, 0x44d73, 0x44d62, 0x44d3e,
                0x44bc6, 0x44d1a, 0x44bb4, 0x44c8c, 0x44c7a,
            )
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Trophy dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "set_shotgun_state":
            targets = (
                0x45325, 0x452e3, 0x4532d, 0x4532d, 0x45319,
                0x452e3, 0x4532d, 0x4532d, 0x45319,
            )
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Weapon state dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "set_rifle_state":
            targets = (
                0x45c6d, 0x45c2b, 0x45c75, 0x45c75, 0x45c75,
                0x45c61, 0x45c2b, 0x45c75, 0x45c75, 0x45c75,
                0x45c61,
            )
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError(f"Weapon state dispatch data no longer matches {name}")
            embedded_data = len(table)
            data += embedded_data
        if name == "fire_hunt_shotgun":
            targets = (
                0x456e9, 0x456a3, 0x4565a, 0x45613, 0x455cc,
                0x45586, 0x45540, 0x454fa, 0x454b4,
            )
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Shotgun dispatch data no longer matches")
            expected_patch = (
                bytes.fromhex("b00300006a03000021030000da0200009302000048020000fd010000b201000067010000"),
                b"".join((target - (address - 0x10000)).to_bytes(4, "little")
                         for target in targets),
                {site: site for site in range(0, 36, 4)}, {}, {},
            )
            patches = C_CODE_PATCHES.get(name, ())
            if not patches or patches[0] != expected_patch:
                raise ValueError("Shotgun table patch no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "draw_hunt_ammo":
            targets = (0x49027, 0x4902e, 0x4902e, 0x49035, 0x4903c)
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Hunt ammo dispatch data no longer matches")
            embedded_data = len(table)
            data += embedded_data
        if name == "hit_range_target":
            targets = (0x4869c, 0x4869f, 0x486a4, 0x486a9, 0x486ae,
                       0x486de, 0x486e1, 0x486f0, 0x486e6, 0x486ed)
            table = b"".join(target.to_bytes(4, "little") for target in targets)
            start = image.file_offset(address)
            if blob[start:start + len(table)] != table:
                raise ValueError("Range target dispatch data no longer matches")
            expected_patch = (
                bytes.fromhex("55010000580100005d0100006201000067010000970100009a010000a90100009f010000a6010000"),
                b"".join((target - (address - 0x10000)).to_bytes(4, "little")
                         for target in targets),
                {site: site for site in range(0, 40, 4)}, {}, {},
            )
            patches = C_CODE_PATCHES.get(name, ())
            if not patches or patches[0] != expected_patch:
                raise ValueError("Range target table patch no longer matches")
            embedded_data = len(table)
            data += embedded_data
        code_size = size - padding - embedded_data
        replacement_bytes = sum(len(patch[1]) for patch in C_CODE_PATCHES.get(name, ()))
        replacement_bytes += sum(len(old) * count
                                 for old, _, count in C_FRAME_SLOT_PATCHES.get(name, ()))
        if name in ("menus", "script_execute", "fire_hunt_shotgun", "hit_range_target"):
            # The separately verified first guard adjusts data, not instructions.
            replacement_bytes -= embedded_data
        # Counting entire replacements also covers overlaps and encoding-only
        # changes conservatively, without attributing them to generated C.
        replacement_bytes = min(code_size, replacement_bytes)
        pragmas = re.findall(r"#pragma\s+aux\s+[^;]*;", text)
        instruction_body = any("=" in pragma and '"' in pragma for pragma in pragmas)
        if re.search(r"\b(?:__asm|_asm)\b", text):
            instruction_body = True
        inline_bytes = 0
        if name in RENDER_INLINE_CONTRACTS and instruction_body:
            start = image.file_offset(address)
            inline_bytes, overlap = renderer_inline_bytes(
                name, text, blob[start:start + size], C_CODE_PATCHES[name])
            replacement_bytes -= overlap
            instruction_body = False
        if name == "reportandexit" and instruction_body:
            start = image.file_offset(address)
            inline_bytes = cache_report_inline_bytes(
                text, blob[start:start + size], C_CODE_PATCHES[name])
            # The BIOS instruction is outside all guarded intervals.
            instruction_body = False
        if name == "allocache" and instruction_body:
            start = image.file_offset(address)
            inline_bytes = cache_allocation_inline_bytes(
                text, blob[start:start + size], C_CODE_PATCHES[name])
            # Both primitives are outside all guarded intervals.
            instruction_body = False
        if name == "suckcache" and instruction_body:
            start = image.file_offset(address)
            inline_bytes = cache_copy_inline_bytes(
                text, blob[start:start + size], C_CODE_PATCHES[name])
            # Reclassify these already-guarded bytes; do not count them twice.
            replacement_bytes -= inline_bytes
            instruction_body = False
        if name in ("find_player_distance", "find_other_player_distance", "palette_fade") and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if name == "palette_fade":
                expected_bodies = ["mov dx,0x3da", "wait1: in al,dx", "test al,8",
                                   "jnz wait1", "wait2: in al,dx", "test al,8", "jz wait2"]
                sequence = bytes.fromhex("66bada03eca80875fbeca80874fb")
                helper, count = "limitrate", 1
            else:
                expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
                sequence = bytes.fromhex("85c07902f7d8")
                helper = "klabs"
                count = 6 if name == "find_player_distance" else 3
            if (bodies != expected_bodies
                    or len(re.findall(r"\b" + helper + r"\s*\(", text)) != count + 1
                    or blob[start:start + size].count(sequence) != count):
                raise ValueError(f"Sector helper inline attribution no longer matches {name}")
            inline_bytes = len(sequence) * count
            instruction_body = False
        if name == "render_hunt_mirrors" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:",
                               "imul edx", "idiv ecx"]
            kernels = (("mirror_abs", "85c07902f7d8", 6),
                       ("mirror_scale", "f7eaf7f9", 1))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count + 1
                           or blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for helper, sequence, count in kernels)):
                raise ValueError("Hunt mirror inline attribution no longer matches")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for _, sequence, count in kernels)
            instruction_body = False
        if name == "aim_at_nearest_bait" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
            instructions = bytes.fromhex("85c07902f7d8")
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or len(re.findall(r"\bbait_abs\s*\(", text)) != 7
                    or blob[start:start + size].count(instructions) != 6):
                raise ValueError("Bait distance inline attribution no longer matches")
            inline_bytes = 6 * len(instructions)
            instruction_body = False
        if name == "draw_hunt_map" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["imul edx", "shrd eax,edx,16", "imul edx",
                               "mov ebx,eax", "mov eax,esi", "mov esi,edx",
                               "imul edi", "add eax,ebx", "adc edx,esi",
                               "shrd eax,edx,16"]
            kernels = (("mulscale16", "f7ea0facd010", 2),
                       ("dmulscale16", "f7ea89c389f089d6f7ef01d811f20facd010", 8))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count + 1
                           or blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for helper, sequence, count in kernels)):
                raise ValueError("Hunting map inline attribution no longer matches")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for _, sequence, count in kernels)
            instruction_body = False
        if name == "hit_range_target" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["cwde", "test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
            instructions = bytes.fromhex("9885c07902f7d8")
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or len(re.findall(r"\btarget_abs\s*\(", text)) != 2
                    or blob[start:start + size].count(instructions) != 1):
                raise ValueError("Range target absolute-value inline attribution no longer matches")
            inline_bytes = len(instructions)
            instruction_body = False
        if name == "draw_overhead_map" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["imul edx", "shrd eax,edx,cl", "imul edx", "shrd eax,edx,16",
                               "imul edx", "mov ebx,eax", "mov eax,esi", "mov esi,edx",
                               "imul edi", "add eax,ebx", "adc edx,esi", "shrd eax,edx,16",
                               "test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
            kernels = (("mulscale", "f7ea0fadd0", 10),
                       ("mulscale16", "f7ea0facd010", 6),
                       ("dmulscale16", "f7ea89c389f089d6f7ef01d811f20facd010", 18),
                       ("klabs", "85c07902f7d8", 1))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count + 1
                           or blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for helper, sequence, count in kernels)):
                raise ValueError("Overhead map inline attribution no longer matches")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for _, sequence, count in kernels)
            instruction_body = False
        if name == "get_player_input" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            sequence = bytes.fromhex("f7ea0facd009")
            if (bodies != ["imul edx", "shrd eax,edx,9"]
                    or len(re.findall(r"\bmulscale9\s*\(", text)) != 5
                    or blob[start:start + size].count(sequence) != 4):
                raise ValueError("Player input inline attribution no longer matches")
            inline_bytes = 24
            instruction_body = False
        if name == "process_player_input" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:",
                               "add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc al,0",
                               "add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc eax,0",
                               "imul edx", "shrd eax,edx,cl"]
            kernels = (("klabs", "85c07902f7d8", 6),
                       ("ksgn", "01db19c039d81400", 1),
                       ("sgn", "01db19c039d883d000", 2),
                       ("mulscale", "f7ea0fadd0", 2))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count + 1
                           or blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for helper, sequence, count in kernels)):
                raise ValueError("Player movement inline attribution no longer matches")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for _, sequence, count in kernels)
            instruction_body = False
        if name == "load_scripts" and instruction_body:
            expected_bodies = [
                "rep stosd", "cmp ecx,4", "jae clear_dwords", "test cl,1",
                "jz clear_words", "stosb", "clear_words:", "shr ecx,1",
                "rep stosw", "jmp clear_done", "clear_dwords:", "test edi,1",
                "jz clear_aligned_word", "stosb", "dec ecx", "clear_aligned_word:",
                "test edi,2", "jz clear_aligned_dword", "stosw", "sub ecx,2",
                "clear_aligned_dword:", "mov ebx,ecx", "shr ecx,2", "rep stosd",
                "test bl,2", "jz clear_last_byte", "stosw", "clear_last_byte:",
                "test bl,1", "jz clear_done", "stosb", "clear_done:",
            ]
            instructions = bytes.fromhex(
                "83f904730df6c1017401aad1e9f366abeb2bf7c7010000007402aa49"
                "f7c702000000740566ab83e90289cbc1e902f3abf6c302740266abf6c3017401aa")
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != 2
                           for helper in ("clearbuf", "clearbufbyte"))
                    or blob[start:start + size].count(instructions) != 1
                    or blob[start:start + size].count(bytes.fromhex("f3ab")) != 2):
                raise ValueError("Script loader inline attribution no longer matches")
            inline_bytes = len(instructions) + 2
            instruction_body = False
        if name == "game_input_timer" and instruction_body:
            expected_bodies = [
                "test eax,eax", "jns absolute_done", "neg eax", "absolute_done:",
                "add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc al,0",
                "cmp ecx,4", "jae copy_dwords", "test cl,1", "jz copy_words",
                "movsb", "copy_words:", "shr ecx,1", "rep movsw", "jmp copy_done",
                "copy_dwords:", "test edi,1", "jz copy_aligned_word", "movsb",
                "dec ecx", "copy_aligned_word:", "test edi,2",
                "jz copy_aligned_dword", "movsw", "sub ecx,2",
                "copy_aligned_dword:", "mov ebx,ecx", "shr ecx,2", "rep movsd",
                "test bl,2", "jz copy_last_byte", "movsw", "copy_last_byte:",
                "test bl,1", "jz copy_done", "movsb", "copy_done:",
            ]
            sequences = (("85c07902f7d8", 4), ("01db19c039d81400", 2),
                         ("83f904730df6c1017401a4d1e9f366a5eb2bf7c7010000007402a449"
                          "f7c702000000740566a583e90289cbc1e902f3a5f6c302740266a5"
                          "f6c3017401a4", 1))
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count
                           for helper, count in (("klabs", 5), ("ksgn", 3),
                                                 ("copybufbyte", 2)))
                    or any(blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for sequence, count in sequences)):
                raise ValueError("Input timer inline attribution no longer matches")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for sequence, count in sequences)
            instruction_body = False
        if name in ("playback", "do_move_things", "get_packets") and instruction_body:
            expected_bodies = ['cmp ecx,4', 'jae copy_dwords', 'test cl,1', 'jz copy_words', 'movsb', 'copy_words:', 'shr ecx,1', 'rep movsw', 'jmp copy_done', 'copy_dwords:', 'test edi,1', 'jz copy_aligned_word', 'movsb', 'dec ecx', 'copy_aligned_word:', 'test edi,2', 'jz copy_aligned_dword', 'movsw', 'sub ecx,2', 'copy_aligned_dword:', 'mov ebx,ecx', 'shr ecx,2', 'rep movsd', 'test bl,2', 'jz copy_last_byte', 'movsw', 'copy_last_byte:', 'test bl,1', 'jz copy_done', 'movsb', 'copy_done:']
            instructions = bytes.fromhex("83f904730df6c1017401a4d1e9f366a5eb2bf7c7010000007402a449f7c702000000740566a583e90289cbc1e902f3a5f6c302740266a5f6c3017401a4")
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            count = 7 if name == "get_packets" else 1
            if (bodies != expected_bodies
                    or len(re.findall(r"\bcopy_bytes\s*\(", text)) != count + 1
                    or blob[start:start + size].count(instructions) != count):
                raise ValueError(f"Inline copy attribution no longer matches {name}")
            inline_bytes = count * len(instructions)
            instruction_body = False
        if name in ("furthest_angle", "furthest_can_see_point", "alter_angle") and instruction_body:
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
            instructions = bytes.fromhex("85c07902f7d8")
            count = 4 if name == "furthest_can_see_point" else 2
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or len(re.findall(r"\bactor_abs\s*\(", text)) != count + 1
                    or blob[start:start + size].count(instructions) != count):
                raise ValueError(f"Actor visibility inline attribution no longer matches {name}")
            inline_bytes = len(instructions) * count
            instruction_body = False
        if name in ("footstep_sound", "player_touched_sprite", "player_step_sound") and instruction_body:
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
            instructions = bytes.fromhex("85c07902f7d8")
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            count = 4 if name == "player_step_sound" else 2
            if (bodies != expected_bodies
                    or len(re.findall(r"\bhunt_abs\s*\(", text)) != count + 1
                    or blob[start:start + size].count(instructions) != count):
                raise ValueError(f"Hunt proximity inline attribution no longer matches {name}")
            inline_bytes = 6 * count
            instruction_body = False
        if name == "initialize_hunt_sprites" and instruction_body:
            expected_bodies = ["test eax,eax", "jns abs_done", "neg eax", "abs_done:",
                               "imul edx", "shrd eax,edx,7"]
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            sequences = ((bytes.fromhex("85c07902f7d8"), 1),
                         (bytes.fromhex("f7ea0facd007"), 4))
            if (bodies != expected_bodies
                    or len(re.findall(r"\bhunt_abs\s*\(", text)) != 2
                    or len(re.findall(r"\btile_scale7\s*\(", text)) != 5
                    or any(blob[start:start + size].count(sequence) != count
                           for sequence, count in sequences)):
                raise ValueError("Hunt initialization inline attribution no longer matches")
            inline_bytes = 30
            instruction_body = False
        if name in ("write_text_screen", "shutdown", "main", "game_exit") and instruction_body:
            if name == "write_text_screen":
                expected_bodies = ["rep stosw"]
                helper = "print_character"
                instructions = bytes.fromhex("f366ab")
            else:
                expected_bodies = ["int 10h"]
                helper = "set_video_mode"
                instructions = bytes.fromhex("cd10")
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or len(re.findall(r"\b" + helper + r"\s*\(", text)) != 2
                    or blob[start:start + size].count(instructions) != 1):
                raise ValueError(f"Startup inline attribution no longer matches {name}")
            inline_bytes = len(instructions)
            instruction_body = False
        if name == "do_interpolations" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            instructions = bytes.fromhex("f7ea0facd010")
            if (bodies != ["imul edx", "shrd eax,edx,16"]
                    or len(re.findall(r"\bscale16\s*\(", text)) != 2
                    or blob[start:start + size].count(instructions) != 1):
                raise ValueError("Fixed-point inline attribution no longer matches")
            inline_bytes = len(instructions)
            instruction_body = False
        if name == "pan_3d_sound" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            instructions = bytes.fromhex("89c2c1fa12c1e00ef7fb")
            if (bodies != ["mov edx,eax", "sar edx,18", "shl eax,14", "idiv ebx"]
                    or len(re.findall(r"\bscale_distance\s*\(", text)) != 2
                    or blob[start:start + size].count(instructions) != 1):
                raise ValueError("Panning inline attribution no longer matches")
            inline_bytes = len(instructions)
            instruction_body = False
        if name == "xyz_sound" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            sequences = (bytes.fromhex("89c2c1fa12c1e00ef7fb"),
                         bytes.fromhex("85c07902f7d8"))
            if (bodies != ["mov edx,eax", "sar edx,18", "shl eax,14", "idiv ebx",
                           "test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != 2
                           for helper in ("scale_distance", "pitch_absolute"))
                    or any(blob[start:start + size].count(sequence) != 1
                           for sequence in sequences)):
                raise ValueError("Positional sound inline attribution no longer matches")
            inline_bytes = sum(map(len, sequences))
            instruction_body = False
        if name == "resize_view" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            instructions = bytes.fromhex("f7eaf7f9")
            if (bodies != ["imul edx", "idiv ecx"]
                    or len(re.findall(r"\bscale_view\s*\(", text)) != 5
                    or blob[start:start + size].count(instructions) != 3):
                raise ValueError("Viewport inline attribution no longer matches")
            inline_bytes = 3 * len(instructions)
            instruction_body = False
        if name == "generic_multi_function" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            instructions = bytes.fromhex("f3a5")
            if (bodies != ["rep movsd"]
                    or len(re.findall(r"\bcopy_words\s*\(", text)) != 2
                    or blob[start:start + size].count(instructions) != 1):
                raise ValueError("Multiplayer copy inline attribution no longer matches")
            inline_bytes = len(instructions)
            instruction_body = False
        if name in ("view", "display_rooms", "draw_background", "animate_sprites", "predict_movement") and instruction_body:
            if name == "view":
                expected_bodies = ["imul edx", "shrd eax,edx,16",
                                   "imul edx", "shrd eax,edx,28",
                                   "mov edx,eax", "sar edx,16", "shl eax,16", "idiv ebx",
                                   "test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
                helper_calls = {"mulscale16": 4, "mulscale28": 3,
                                "divscale16": 3, "camera_abs": 11}
                sequences = (("f7ea0facd010", 3), ("f7ea0facd01c", 2),
                             ("89c2c1fa10c1e010f7fb", 1), ("85c07902f7d8", 10))
            elif name == "display_rooms":
                expected_bodies = ["imul edx", "shrd eax,edx,16"]
                helper_calls = {"mulscale16": 7}
                sequences = (("f7ea0facd010", 6),)
            elif name == "predict_movement":
                expected_bodies = ["imul edx", "shrd eax,edx,16",
                                   "test eax,eax", "jns abs_done", "neg eax", "abs_done:",
                                   "add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc eax,0"]
                helper_calls = {"mulscale16": 11, "prediction_abs": 6, "sign": 3}
                sequences = (("f7ea0facd010", 7), ("85c07902f7d8", 5),
                             ("01db19c039d883d000", 2))
            elif name == "animate_sprites":
                expected_bodies = ["imul edx", "shrd eax,edx,16",
                                   "test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
                helper_calls = {"mulscale16": 7, "animation_abs": 5}
                sequences = (("f7ea0facd010", 6), ("85c07902f7d8", 4))
            else:
                expected_bodies = ["imul edx", "idiv ecx"]
                helper_calls = {"scale_background": 4}
                sequences = (("f7eaf7f9", 3),)
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            if (bodies != expected_bodies
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != count
                           for helper, count in helper_calls.items())
                    or any(blob[start:start + size].count(bytes.fromhex(sequence)) != count
                           for sequence, count in sequences)):
                raise ValueError(f"View inline attribution no longer matches {name}")
            inline_bytes = sum(len(bytes.fromhex(sequence)) * count
                               for sequence, count in sequences)
            instruction_body = False
        if name == "execute_scripts" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            instructions = bytes.fromhex("85c07902f7d8")
            if (bodies != ["test eax,eax", "jns abs_done", "neg eax", "abs_done:"]
                    or len(re.findall(r"\bklabs\s*\(", text)) != 3
                    or blob[start:start + size].count(instructions) != 2):
                raise ValueError("Script execution absolute-value attribution no longer matches")
            inline_bytes = 2 * len(instructions)
            instruction_body = False
        if name == "script_execute" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            sequences = ((bytes.fromhex("85c07902f7d8"), 3),
                         (bytes.fromhex("01db19c039d81400"), 2))
            if (bodies != ["test eax,eax", "jns abs_done", "neg eax", "abs_done:",
                           "add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc al,0"]
                    or len(re.findall(r"\bklabs\s*\(", text)) != 4
                    or len(re.findall(r"\bksgn\s*\(", text)) != 3
                    or any(blob[start:start + size].count(sequence) != count
                           for sequence, count in sequences)):
                raise ValueError("Runtime interpreter inline attribution no longer matches")
            inline_bytes = sum(len(sequence) * count for sequence, count in sequences)
            instruction_body = False
        if name == "move_actor" and instruction_body:
            bodies = re.findall(r'"([^"]*)"', " ".join(pragmas))
            start = image.file_offset(address)
            sequences = ((bytes.fromhex("01db19c039d81400"), 2),
                         (bytes.fromhex("f7ea0fadd0"), 2))
            identity = (r"#pragma\s+aux\s+classification\s*=\s*parm\s+nomemory\s*"
                        r"\[di\]\s*value\s*\[di\]\s*modify\s+exact\s*\[\s*\]\s*;")
            if (bodies != ["add ebx,ebx", "sbb eax,eax", "cmp eax,ebx", "adc al,0",
                           "imul edx", "shrd eax,edx,cl"]
                    or not re.search(identity, text)
                    or len(re.findall(r"\bclassification\s*\(", text)) != 2
                    or any(len(re.findall(r"\b" + helper + r"\s*\(", text)) != 3
                           for helper in ("actor_sign", "mulscale"))
                    or any(blob[start:start + size].count(sequence) != count
                           for sequence, count in sequences)):
                raise ValueError("Actor movement inline attribution no longer matches")
            inline_bytes = sum(len(sequence) * count for sequence, count in sequences)
            instruction_body = False
        uncertain = code_size - replacement_bytes if instruction_body else 0
        generated = code_size - replacement_bytes - uncertain - inline_bytes
        verified_inline += inline_bytes
        compiler += generated
        patched += replacement_bytes
        inline_uncertain += uncertain
        rows.append({
            "span": name,
            "compiler_bytes_lower_bound": generated,
            "patch_bytes_upper_bound": replacement_bytes,
            "inline_containing_bytes_unattributed": uncertain,
            "verified_inline_bytes": inline_bytes,
        })

    manifest = json.loads((ROOT / "tools/data/library-layout.json").read_text())
    restored_pinned = sum(size for _, address, size, _ in CODE
                          if any(module.base <= address < address + size <= module.base + module.size
                                 for module in MODULES))
    external = sum(module.size for module in MODULES) - restored_pinned
    external += sum(section["size"] for library in manifest.values()
                    for section in library["sections"])
    standalone = assembly + compiler + patched + inline_uncertain + verified_inline
    whole = standalone + external
    authored_upper = assembly + patched + inline_uncertain + verified_inline
    return {
        "executable_sha256": TARGET,
        "scope": "Registered code-bearing spans, including embedded data and alignment except declared C data",
        "declared_c_data_bytes_excluded": data,
        "standalone_code_bearing_bytes": standalone,
        "assembly_source_bytes_upper_bound": assembly,
        "compiler_bytes_lower_bound": compiler,
        "patch_bytes_upper_bound": patched,
        "inline_containing_bytes_unattributed": inline_uncertain,
        "verified_inline_bytes": verified_inline,
        "standalone_assembly_percent_upper_bound": 100 * authored_upper / standalone,
        "registered_pinned_object_bytes": restored_pinned,
        "pinned_object_code_bytes_unattributed": external,
        "whole_code_bearing_bytes": whole,
        "whole_assembly_percent_upper_bound": 100 * (authored_upper + external) / whole,
        "c_spans": rows,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("executable", type=Path)
    args = parser.parse_args()
    print(json.dumps(report(args.executable), indent=2))


if __name__ == "__main__":
    main()
