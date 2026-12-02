tr1pp@serpentine-pc:/mnt/d/Sync/Study/M1.1/УВК/6/6.B/bin$ ./ilp-small
sum  k1      0.818 ns/el
sum  k2      0.409 ns/el
sum  k4      0.206 ns/el
sum  k8      0.104 ns/el
poly horner     6.204 ns/el, checksum=9877.8
poly estrin     3.845 ns/el, checksum=9877.8
poly horner4    4.270 ns/el, checksum=9877.8
maxdiff horner/estrin = 4.76837e-07
maxdiff horner/horner4 = 0
sum diff k1/k8 = 0
sink = 9877.8

tr1pp@serpentine-pc:/mnt/d/Sync/Study/M1.1/УВК/6/6.B/bin$ ./ilp-large
sum  k1      0.864 ns/el
sum  k2      0.409 ns/el
sum  k4      0.272 ns/el
sum  k8      0.147 ns/el
poly horner     6.237 ns/el, checksum=1.20589e+06
poly estrin     3.944 ns/el, checksum=1.20589e+06
poly horner4    4.321 ns/el, checksum=1.20589e+06
maxdiff horner/estrin = 7.15256e-07
maxdiff horner/horner4 = 0
sum diff k1/k8 = 0.03125
sink = 1.20589e+06
