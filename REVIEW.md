# Review notes

Scope: the app as of upstream `1dfefed`, plus this fork. Severity: P1 crash, P2 wrong or unsafe, P3 cleanup.

| Severity | Site | Finding | Status |
| --- | --- | --- | --- |
| P1 | `helpers/yrm100x_module.c` `_m100_info_helper` | `malloc(0)` and unchecked length, crash on floating RX | fixed, host test |
| P1 | `helpers/yrm100x_module.c` `_m100_info_helper` | reused buffer not resized; `strlen` on unterminated memory | fixed |
| P1 | `helpers/yrm100x_module.c` `m100_module_info_alloc` | info pointers uninitialized, `free()` on garbage | fixed |
| P1 | `app.c` `uhf_reader_app_free` / `view_read.c` | default M6E left the YRM worker unset, so free and read dereferenced garbage | fixed |
| P1 | `view_config.c` `view_config_alloc` | baud default index 2 is 384000, outside the module range | fixed to 115200 |
| P1 | `view_config.c` `uhf_reader_setting_3_change` | `uart_helper_send` into a freed helper for YRM100 | fixed |
| P1 | `view_config.c` region default | USA transmits outside the Thai band | fixed to CN1 |
| P1 | `views/view_config.c` `yrm100_apply_settings` | no baud detection; a module left at 9600 or 19200 was unreachable | fixed, probes 115200/19200/9600 on connect |
| P2 | `helpers/yrm100x_module.c` `setup_and_send_rx` | length 1 or 2 underflows `length - 3` | fixed by parser |
| P2 | `helpers/yrm100x_buffer.c` `uhf_buffer_alloc` | `closed` uninitialized | fixed |
| P2 | `views/view_read.c` `convert_to_hex_string` | no NUL, and a literal returned to `free()` | fixed |
| P2 | `helpers/yrm100x_module.c` `m100_set_transmitting_power` | sent dBm where the wire wants hundredths | fixed |
| P2 | `helpers/yrm100x_module.h` defaults | region US, power 20 dBm | fixed to CN1, 12 dBm |
| P2 | `view_config.c` power default | 1500 is an M6E value, the YRM wants 12 | fixed |
| P3 | `views/view_about.c` | old About was prose only, no wiring | now wiring page plus details |
| P3 | `helpers/yrm100x_worker.c` `read_bank_till_max_length` | no retry budget on repeated empty replies | left, tag is selected before the loop |
| P3 | `helpers/yrm100x_module.c` | checksum is validated, CRC of the info frame is not | left, info frames have no CRC |

## Device checks

2026-12-07, commit c0059ff:

- Installed to `/ext/apps/UHF/simultaneous_rfid_reader.fap`; `loader info` 8 s later: `Application "Simultaneous UHF RFID Reader" is running`.
- Card copy md5 `7d3317a5787a56f22575fb5374f61c38`, size 82300, identical to the host build.
- Pending operator confirmation: Configure shows YRM100 / 115200 / China 900 / 12, About opens the diagram page and Details, no crash on the YRM path with the harness unplugged.
- Tag read pending, no UHF tag on hand.
