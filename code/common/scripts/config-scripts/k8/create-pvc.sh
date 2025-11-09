
echo "*********************************"
echo "* Script to creare pvcs  *"
echo "*********************************"
###
### SCP: 7778. NRF: 7779. AMF: 7777. SMF: 7780. AUSF: 7781. UDM: 7782. UDR: 7783.
### NSSF: 7784. PCF: 7785. BSF: 7786.

kubectl apply -f /root/5GSA-K8/NRF/k8/5g-nrf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/SCP/k8/5g-scp-pvc.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/BSF/k8/5g-bsf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/UDM/k8/5g-udm-pvc.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/UDR/k8/5g-udr-pvc.yaml
sleep 2

kubectl apply -f /root/5GSA-K8/AUSF/k8/5g-ausf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/AMF2/k8/5g-amf-pvc.yaml
sleep 2
#kubectl apply -f /root/AMF2/k8/5g-amf-pvc.yaml

##kubectl apply -f /root/5GSA-K8/SMF/k8/5g-smf-pvc.yaml

kubectl apply -f /root/5GSA-K8/SMF/k8/5g-smf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/PCF/k8/5g-pcf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/NSSF/k8/5g-nssf-pvc.yaml
sleep 2
kubectl apply -f /root/5GSA-K8/UPF/k8/5g-upf-pvc.yaml




