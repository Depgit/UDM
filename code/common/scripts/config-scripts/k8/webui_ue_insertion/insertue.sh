ue_imsi_old=404300000016004
ue_imsi_new=$((ue_imsi_old+1))


start_gnb=1

noOfUe=10000


for ((start_gnb;start_gnb<$((noOfUe+1));start_gnb++))
do
	sed -i "s/$ue_imsi_old/$ue_imsi_new/g" cmdcurl.sh
	./cmdcurl.sh 
	ue_imsi_old=$ue_imsi_new
	ue_imsi_new=$((ue_imsi_new+1))

done


