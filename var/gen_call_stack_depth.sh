#!/bin/bash
for ((I=0;I<=$1;++I))
do
	echo "if (!__builtin_frame_address(${I}u)) return ${I}u;"
done
unset I
