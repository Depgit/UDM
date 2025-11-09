This listener, written in golang, listens to http port over port number 8080. It pareses the json payload of the received http request and writes the received data, if contains msisdn key, in a file with name [receivedmsisdn]_date.txt in  data directory. To collect cdr data with this listener.
* Copy the lister to a machine where you want to collect call data records
* Run the listener with : go run listen.go
* Received http data on port 8080 with msisdn key in json payload would now be written in a text file created in data directory.
* Provide the listener address in smf.cdr.addr to smf.yaml