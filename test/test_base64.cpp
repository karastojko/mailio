#define BOOST_TEST_MODULE base64_test

#include <boost/test/unit_test.hpp>
#include <mailio/base64.hpp>


BOOST_AUTO_TEST_CASE(decode_across_line_breaks)
{
    mailio::base64 decoder(76, 76);
    using lines = std::vector<std::string>;
    BOOST_CHECK_EQUAL(decoder.decode(lines{"AA", "AB"}), std::string("\0\0\1", 3));
    BOOST_CHECK_EQUAL(decoder.decode(lines{"Z", "", "m", "9", "vY", "g", "=", "="}), "foob");
    BOOST_CHECK_EQUAL(decoder.decode(lines{"Zm9", "vY", "mE", "="}), "fooba");
    BOOST_CHECK_EQUAL(decoder.decode(lines{"Z", "m8"}), "fo");
}
