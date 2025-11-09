#!/bin/bash
# Start the cron service
crontab /opt/crontab_cmd
service cron start &&
cd /5gsa/install/bin/ && ./5gsa-udmd -c /5gsa/install/etc/5gsa/udm.yaml
