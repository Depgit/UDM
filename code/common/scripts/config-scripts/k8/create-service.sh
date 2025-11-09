
echo "*********************************"
echo "* Script to create service*"
echo "*********************************"
###
### SCP: 7778. NRF: 7779. AMF: 7777. SMF: 7780. AUSF: 7781. UDM: 7782. UDR: 7783.
### NSSF: 7784. PCF: 7785. BSF: 7786.

kubectl apply -f /root/5GSA-K8/NRF/k8/5g-nrf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/SCP/k8/5g-scp-service.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/BSF/k8/5g-bsf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/UDM/k8/5g-udm-service.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/UDR/k8/5g-udr-service.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/AUSF/k8/5g-ausf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/AMF2/k8/5g-amf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/SMF/k8/5g-smf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/PCF/k8/5g-pcf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/NSSF/k8/5g-nssf-service.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/UPF/k8/5g-upf-service.yaml




