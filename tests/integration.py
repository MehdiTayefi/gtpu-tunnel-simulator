import os
import select
import socket
import subprocess as sp

with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
    probe.bind(("127.0.0.1", 0))
    address = probe.getsockname()
env = dict(os.environ, GTP_PORT=str(address[1]))
server = sp.Popen(["build/upf"], stdout=sp.PIPE, env=env, bufsize=0)

def expect(fragment):
    if not select.select([server.stdout], [], [], 4)[0]:
        raise TimeoutError(fragment)
    line = server.stdout.readline().decode().strip()
    print(line, flush=True)
    if fragment not in line:
        raise RuntimeError(f"Expected {fragment!r}, got {line!r}")

def client(*args):
    sp.run(["build/gnodeb", *args], env=env, timeout=5, check=True)

try:
    expect("READY")
    client("echo")
    expect("Echo Response")
    for teid, msg, count, size in [
        ("1001", "Hello", 1, 33), ("1002", "LTE", 1, 31),
        ("1001", "5G", 2, 63)]:
        client("send", teid, msg)
        expect(f"TEID={teid} packets={count} bytes={size} text={msg}")
    client("send", "9999", "unknown")
    expect("DROP unknown TEID=9999")
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
        sock.settimeout(2)
        for raw, reason in [(b"\x30", "invalid or unsupported"),
                            (bytes.fromhex("30ff0001000003e900"), "invalid inner IP")]:
            sock.sendto(raw, address)
            expect("DROP " + reason)
        sock.sendto(bytes.fromhex("320100040000000012340000"), address)
        if sock.recv(64) != bytes.fromhex("3202000600000000123400000e00"):
            raise RuntimeError("Unexpected Echo Response bytes")
        expect("Echo Response seq=4660")
    print("Integration PASS")
finally:
    server.terminate()
    server.wait(timeout=3)
