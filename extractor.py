import re

def remove_href_from_svg(svg_content):
    """Remove all href attributes from SVG content."""
    # Pattern to match href attributes: href="..." or xlink:href="..."
    patterns = [
        r'\s+href\s*=\s*["\'][^"\']*["\']',
        r'\s+xlink:href\s*=\s*["\'][^"\']*["\']'
    ]
    
    cleaned_content = svg_content
    for pattern in patterns:
        cleaned_content = re.sub(pattern, '', cleaned_content)
    
    return cleaned_content

def main():
    input_file = "test.svg"
    output_file = "output.svg"
    
    try:
        # Read the input SVG file
        with open(input_file, 'r', encoding='utf-8') as file:
            svg_content = file.read()
        
        # Remove href attributes
        cleaned_content = remove_href_from_svg(svg_content)
        
        # Write to output file
        with open(output_file, 'w', encoding='utf-8') as file:
            file.write(cleaned_content)
        
        print(f"Successfully cleaned SVG: {input_file} -> {output_file}")
        
    except FileNotFoundError:
        print(f"Error: {input_file} not found!")
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    main()