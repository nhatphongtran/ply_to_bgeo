#include <GU/GU_Detail.h>
#include <GA/GA_Attribute.h>
#include <GA/GA_Handle.h>
#include <UT/UT_Args.h>
#include <iostream>
#include <iomanip>

void printSeparator() {
    std::cout << "--------------------------------------------------------" << std::endl;
}

int main(int argc, char *argv[])
{
    if (argc < 3) {
        std::cerr << "Usage: ply_to_bgeo <input.ply> <output.bgeo.sc>" << std::endl;
        return 1;
    }

    const char* inputPath = argv[1];
    const char* outputPath = argv[2];

    GU_Detail gdp;

    printSeparator();
    std::cout << "[INFO] Target Input:  " << inputPath << std::endl;
    std::cout << "[INFO] Target Output: " << outputPath << std::endl;
    std::cout << "[STATUS] Loading PLY..." << std::endl;

    if (!gdp.load(inputPath).success()) {
        std::cerr << "[ERROR] Failed to load: " << inputPath << std::endl;
        return 1;
    }

    printSeparator();
    std::cout << "GEOMETRY STATISTICS:" << std::endl;
    std::cout << "  Points:     " << gdp.getNumPoints() << std::endl;
    std::cout << "  Primitives: " << gdp.getNumPrimitives() << std::endl;
    
    std::cout << "\nPOINT ATTRIBUTES:" << std::endl;
    
    const GA_AttributeDict &ptAttrs = gdp.getAttributes().getDict(GA_ATTRIB_POINT);
    
    for (GA_AttributeDict::iterator it = ptAttrs.begin(); !it.atEnd(); ++it) {
        GA_Attribute *attr = it.attrib();
        if (attr) {
            // Report name, tuple size (1 for float, 3 for vector), and storage type
            std::cout << "    - " << std::left << std::setw(20) << attr->getName() 
                      << " [Size: " << attr->getTupleSize() << "]"
                      << " [Storage: " << GA_StorageClass(attr->getStorageClass()) << "]" 
                      << std::endl;
        }
    }

    printSeparator();

    std::cout << "[STATUS] Writing BGEO..." << std::endl;
    if (!gdp.save(outputPath, nullptr).success()) {
        std::cerr << "[ERROR] Failed to save to: " << outputPath << std::endl;
        return 1;
    }

    std::cout << "[DONE] Successfully converted to " << outputPath << std::endl;
    printSeparator();

    return 0;
}
