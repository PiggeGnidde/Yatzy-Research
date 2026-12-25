# Skala för 10 000 GE

Kör `bash run.sh` med pyosys 0.72 i en egen katalog. Se [resultaten](results.csv). Samma grindmodell som i [trio](../trio/README.md). Signerade operander. iq beräknar en komplex produkt med fyra reella multiplikationer och två summor eller differenser. fir är en skalärprodukt med fyra variabla koefficienter utan fördröjningsregister. mac inkluderar ett 32-bitars ackumulatorregister med omslag. Övriga fall är kombinatoriska. Inga tidskrav eller fysiska areor. Resultaten gäller dessa RTL-uttryck och detta syntesflöde.
