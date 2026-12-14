# Security

This is an exploration project. The firmware in `src/main.cpp` was written to try sensors, Blynk, and a local XAMPP server out on a nodemcuv2 board. It is not a finished product, and it should not be deployed to protect a real space or handle real credentials.

## Reporting a problem

Report security problems privately through my GitHub profile at https://github.com/Jars44. Do not post tokens, passwords, or other secrets in a public issue. If a report needs code details, send the smallest reproduction you can, with secrets removed.

## Handling secrets

The sketch currently keeps Blynk, WiFi, and XAMPP server values in source form. Treat values like those as private. Anyone reusing this sketch should move them out of source, rotate anything that was ever committed, and keep local configuration out of version control.

There is no release process and no supported version to patch. Fixes land on the main branch when I get to them.
