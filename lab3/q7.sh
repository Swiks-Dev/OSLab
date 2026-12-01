#!/bin/bash

echo "Cpu Detail"
echo "$(lscpu | grep "Model name")"
echo
echo "Memory Usage"
echo "$(free -h)"
echo
echo "Disk Usage"
echo
echo "$(df -hT)"

