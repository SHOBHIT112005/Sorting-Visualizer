# Sorting Algorithm Visualizer

A dynamic visualization tool built with SFML (Simple and Fast Multimedia Library) that demonstrates various sorting algorithms in real-time. This application provides an interactive way to understand how different sorting algorithms work by showing their step-by-step execution through visual representation.

## Features

- Real-time visualization of sorting algorithms
- Multiple sorting algorithms implemented:
  - Bubble Sort
  - Insertion Sort
  - Merge Sort
  - Heap Sort
- Interactive controls:
  - Adjust array size
  - Generate new random arrays
  - Select different sorting algorithms
- Visual feedback:
  - Red: Currently comparing/active elements
  - Green: Sorted elements
  - Cyan: Unsorted elements

## Requirements

- SFML Library (Simple and Fast Multimedia Library)
- C++ Compiler with C++11 support or higher
- Windows Operating System (for included DLLs)

## Dependencies

The project includes necessary SFML DLLs for Windows:
- sfml-audio-3.dll
- sfml-graphics-3.dll
- sfml-network-3.dll
- sfml-system-3.dll
- sfml-window-3.dll
- libgcc_s_seh-1.dll
- libstdc++-6.dll
- libwinpthread-1.dll

Font files required:
- arial.ttf (and its variants)

## Controls

- **N**: Generate a new random array
- **Up Arrow**: Increase array size
- **Down Arrow**: Decrease array size
- **B**: Run Bubble Sort
- **I**: Run Insertion Sort
- **M**: Run Merge Sort
- **H**: Run Heap Sort

## Algorithm Implementations

### Bubble Sort
- Time Complexity: O(n²)
- Space Complexity: O(1)
- Repeatedly steps through the list, compares adjacent elements, and swaps them if they are in the wrong order.

### Insertion Sort
- Time Complexity: O(n²)
- Space Complexity: O(1)
- Builds the final sorted array one item at a time by repeatedly inserting a new element into the sorted portion of the array.

### Merge Sort
- Time Complexity: O(n log n)
- Space Complexity: O(n)
- Divides the array into two halves, recursively sorts them, and then merges the sorted halves.

### Heap Sort
- Time Complexity: O(n log n)
- Space Complexity: O(1)
- Creates a heap data structure and repeatedly extracts the maximum element to build the sorted array.

## Technical Details

### Window Properties
- Width: 1280 pixels
- Height: 720 pixels
- Framerate: Limited to 120 FPS

### Visualization
- Each element is represented as a vertical bar
- Bar height represents the element's value
- Bar width is calculated based on the window width and array size
- Maximum array size: 500 elements
- Minimum array size: 10 elements

### Animation
- Real-time visual updates during sorting
- Color-coded elements to show sorting progress
- Smooth transitions between states
- Final completion animation showing the sorted array

## Code Structure

The main components of the code include:

1. **Main Loop**: Handles window creation, event processing, and visualization updates
2. **Rendering Functions**: 
   - `renderArray`: Draws the array elements as bars
   - `displayUI`: Shows status and control information
3. **Array Management**:
   - `generateArray`: Creates random arrays of specified sizes
4. **Sorting Algorithms**: Each with its own implementation and visualization
5. **Animation Helpers**:
   - `finishAnimation`: Shows completion animation
   - `processEvents`: Handles window events during sorting

## Build Instructions

1. Ensure you have a C++ compiler and SFML library installed
2. Include all required DLL files in the project directory
3. Include the arial.ttf font file
4. Compile the code with SFML linking flags
5. Run the executable

## Performance Considerations

- The visualization speed is controlled by the framerate limit (120 FPS)
- Larger arrays will result in thinner bars but more elements to sort
- The application includes event handling to ensure responsive UI during sorting
- Sleep delays are implemented where necessary to make the visualization clear

## Error Handling

The application includes basic error handling for:
- Font loading failures
- Window event processing
- Array size boundaries
- Window closure during sorting operations

## License

This project is available for educational purposes and can be freely used and modified.

## Contributions

Feel free to contribute to this project by:
- Adding new sorting algorithms
- Improving visualization features
- Enhancing UI/UX
- Optimizing performance
- Adding new features