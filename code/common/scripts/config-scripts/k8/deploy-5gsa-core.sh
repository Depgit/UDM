
echo "*********************************"
echo "* Script to deploy all node of 5gsa code in  environment using scripts  *"
echo "*********************************"

#Requirements  Cluster should ready with regisrty and ceph. For creating cluster use scripts which are available on cbt.

#step 1.Push all node images to registery
./push_image_to_registry

#step 2.Create pvc for all node in ceph service.
./create-pvc.sh

#step 3. Create service for all node.
./create-service.sh

#step 4. Create configmap for all node
./create-configmap

#step 5. Create deployments for all node
./create-deployments

 

