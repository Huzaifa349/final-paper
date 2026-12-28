
#!/bin/bash

# Ask the user for a filename
echo "================================"
echo "       FILE CONTENT VIEWER"
echo "================================"

read -p "Enter filename: " filename

# Check whether the file exists and is a regular file
if [ -f "$filename" ]; then

    echo ""
    echo "File found! Displaying contents:"
    echo "--------------------------------"

    cat "$filename"

else

    echo "File not found"

fi
