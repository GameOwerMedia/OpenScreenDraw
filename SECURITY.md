# Security policy

OpenScreenDraw has no network code. It writes files only next to its own executable, writes the registry only when you enable or disable *Start with Windows* (`HKCU\Software\Microsoft\Windows\CurrentVersion\Run`), and reads raw mouse input only while the laser pointer is on.

If you find a security issue (for example a way for another process to make OpenScreenDraw run code, read input it should not, or write outside its folder), please report it privately through GitHub: **Security → Report a vulnerability** on this repository. Do not open a public issue for it.

Supported version: the latest release on `main`.
