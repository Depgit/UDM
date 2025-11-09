# Make Mongo image 
# 
# docker build -t 5gsamongo -f Dockerfile_Name .
docker build -t 5gsamongo .
docker save -o mongo.tar 5gsamongo:latest
#scp mongo.tar root@192.168.138.37:/root/
#echo "Load this mongo.tar at worker node"
