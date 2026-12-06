#include <thread>

#include "Tests.hpp"
#include "args.hxx"

int main(int argc, char* argv[])
{
    args::ArgumentParser parser("This is a collection of tests for Thax emulator");
    args::Group commands(parser, "commands");
    args::Group arguments(parser, "arguments", args::Group::Validators::DontCare, args::Options::Global);
    args::ValueFlag<std::string> sst_dir(arguments, "path", "", {"sst-dir"});
    args::ValueFlag<std::string> mooneye_dir(arguments, "path", "", {"mooneye-dir"});
    args::ValueFlag<std::string> blargg_dir(arguments, "path", "", {"blargg-dir"});
    args::ValueFlag<std::string> bootrom_dir(arguments, "path", "", {"bootrom-dir"});
    args::HelpFlag h(arguments, "help", "help", {'h', "help"});

    try
    {
        parser.ParseCLI(argc, argv);

        std::optional<std::filesystem::path> bootrom = std::nullopt;
        if (bootrom_dir)
        {
            bootrom = bootrom_dir.Get();
        }

        if (mooneye_dir)
        {
            CheckMooneye(bootrom, mooneye_dir.Get());
        }
        if (sst_dir)
        {
            CheckSST(sst_dir.Get());
        }
        if (blargg_dir)
        {
            CheckBlargg(blargg_dir.Get());
        }
    }
    catch (const args::Help&)
    {
        std::cout << parser;
    }
    catch (args::Error& e)
    {
        std::cerr << e.what() << std::endl << parser;
        return 1;
    }

    return 0;
}