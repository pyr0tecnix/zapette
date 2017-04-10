#!/bin/sh

IP=192.168.4.1

if [ $# != 0 ]; then
    FILES="$*"
else
    FILES=www/*
fi

echo `date`

for f in $FILES; do
  size=`ls -l $f | awk '{print $5}'`
	echo "Uploading $f ($size bytes)"
  curl  -F file=@$f http://$IP/upload
done
