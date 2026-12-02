def handle_error(error_message):
    print(f"Error: {error_message}")

# Example usage
try:
    # Simulate an error
    raise ValueError("Something went wrong!")
except Exception as e:
    handle_error(str(e))
