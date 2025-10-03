#! /bin/bash
echo "400, 800, 1600, 3200" >serial.csv
for j in {1..10}; do
  for i in 400 800 1600 3200; do
    ./serial.out $i >>serial.csv
  done
  echo "" >>serial.csv
done
