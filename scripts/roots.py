"""Bundle the build host's Mozilla roots for curl/mbedTLS."""
import pathlib, sys
pem = pathlib.Path(sys.argv[1]).read_bytes()
assert pem.count(b'BEGIN CERTIFICATE') > 50
with pathlib.Path('include/roots.h').open('w') as f:
    f.write('static const unsigned char ca_pem[] = {\n')
    for i in range(0,len(pem),24):
        f.write(','.join(map(str,pem[i:i+24]))+',\n')
    f.write('};\n')
