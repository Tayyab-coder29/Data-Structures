from datasets import load_dataset

# Load GoEmotions dataset
dataset = load_dataset("go_emotions")

# Show some info about it
print(dataset)
print(dataset["train"][0])
