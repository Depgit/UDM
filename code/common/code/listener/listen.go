package main

import (
	"context"
	"encoding/json"
	"fmt"
	"io/ioutil"
	"log"
	"net/http"
//	"os"
	"path/filepath"
	"sync"
	"time"

	"go.mongodb.org/mongo-driver/bson"
	"go.mongodb.org/mongo-driver/mongo"
	"go.mongodb.org/mongo-driver/mongo/options"
)

type RequestData struct {
	MSISDN string                 `json:"msisdn"`
	Data   map[string]interface{} `json:"data"`
}

type FileData struct {
	Requests      []string
	LastTimestamp time.Time
	Index         int
}

var (
	dataDir      = "./data"
	fileDataMap  map[string]*FileData
	fileWriteMap map[string]time.Time
	lock         sync.Mutex
	mongoClient  *mongo.Client
)

func main() {
	// Connect to MongoDB
	connectMongoDB()

	// Initialize file data and write maps
	fileDataMap = make(map[string]*FileData)
	fileWriteMap = make(map[string]time.Time)

	http.HandleFunc("/", handleRequest)
	fmt.Println("Server listening on port 8080")
	log.Fatal(http.ListenAndServe(":8080", nil))
}

func handleRequest(w http.ResponseWriter, r *http.Request) {
	// Read the request body
	body, err := ioutil.ReadAll(r.Body)
	if err != nil {
		http.Error(w, "Failed to read request body", http.StatusInternalServerError)
		return
	}

	// Unmarshal the JSON payload into the RequestData struct
	var requestData RequestData
	err = json.Unmarshal(body, &requestData)
	if err != nil {
		http.Error(w, "Failed to parse request body", http.StatusBadRequest)
		return
	}

	// Get the value of 'msisdn' from the RequestData struct
	msisdn := requestData.MSISDN
	if msisdn == "" {
		http.Error(w, "Missing 'msisdn' key", http.StatusBadRequest)
		return
	}

	// Get or create the file data for the msisdn
	lock.Lock()
	fileData, ok := fileDataMap[msisdn]
	if !ok {
		fileData = &FileData{}
		fileDataMap[msisdn] = fileData
	}

	// Generate the filename based on msisdn and timestamp
	timestamp := time.Now().Format("02_01_06_15:04:05") // Format: day_month_year_hour:minute:second
	filename := fmt.Sprintf("%s_%s.txt", msisdn, timestamp)
	filepath := filepath.Join(dataDir, filename)

	// Generate the circular index identifier
	index := fileData.Index
	fileData.Index = (index + 1) % 100 // Circular index (0-99)

	// Prepare the data to be written in the file
	data := fmt.Sprintf("Circular Index: %02d\n", index)
	data += fmt.Sprintf("Timestamp: %s\n", timestamp)
	data += string(body) + "\n"

	// Write the data to the file
	fileData.Requests = append(fileData.Requests, data)
	fileData.LastTimestamp = time.Now()

	err = ioutil.WriteFile(filepath, []byte(concatenateRequests(fileData.Requests)), 0644)
	if err != nil {
		http.Error(w, "Failed to write data to file", http.StatusInternalServerError)
		return
	}

	// Store the data in MongoDB
	storeDataInMongoDB(msisdn, concatenateRequests(fileData.Requests))

	// Update the file write map
	fileWriteMap[msisdn] = time.Now()

	// Clear the requests for the msisdn if more than 30 seconds have elapsed since the last request
	if time.Since(fileWriteMap[msisdn]) > 30*time.Second {
		delete(fileDataMap, msisdn)
		delete(fileWriteMap, msisdn)
	}

	lock.Unlock()

	fmt.Fprintf(w, "Data received successfully")
}

func concatenateRequests(requests []string) string {
	return fmt.Sprintf("%s", requests)
}

func connectMongoDB() {
	// Set up MongoDB client options
	clientOptions := options.Client().ApplyURI("mongodb://localhost:27017")

	// Connect to MongoDB
	client, err := mongo.Connect(context.Background(), clientOptions)
	if err != nil {
		log.Fatal(err)
	}

	// Ping the MongoDB server to verify the connection
	err = client.Ping(context.Background(), nil)
	if err != nil {
		log.Fatal(err)
	}

	mongoClient = client
}

func storeDataInMongoDB(msisdn string, data string) {
	// Access the database and collection
	collection := mongoClient.Database("mydb").Collection("data")

	// Create a document
	document := bson.M{
		"msisdn": msisdn,
		"data":   data,
	}

	// Insert the document into MongoDB
	_, err := collection.InsertOne(context.Background(), document)
	if err != nil {
		log.Printf("Failed to insert data into MongoDB: %v", err)
	}
}

