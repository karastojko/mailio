#define BOOST_TEST_MODULE q_codec_test

#include <boost/test/unit_test.hpp>
#include <mailio/message.hpp>
#include <mailio/q_codec.hpp>


BOOST_AUTO_TEST_CASE(adjacent_encoded_words)
{
    mailio::q_codec decoder(76, 76);
    auto decoded = [&decoder](const std::string& text) {
        return std::get<0>(decoder.check_decode(text));
    };

    BOOST_CHECK_EQUAL(decoded("=?UTF-8?B?15TXldeT16LXlCDXotecINeQ15kg15TXoteR16jXqiDXqtep15zXlQ==?=  "
        "=?UTF-8?B?150g16rXp9eV16TXqteZINeR16rXm9eg15nXqiDXnNep15vXmdeo15nXnQ==?="),
        "הודעה על אי העברת תשלום תקופתי בתכנית לשכירים");
    BOOST_CHECK_EQUAL(decoded("=?utf-8?Q?=D7=93=D7=99=D7=90=D7=92=D7=95_=D7=99=D7=A1?="), "דיאגו יס");
    BOOST_CHECK_EQUAL(decoded("=?UTF-8?Q?Test_?=\r\n\t=?UTF-8?Q?file?="), "Test file");
    BOOST_CHECK_EQUAL(decoded("Test? =?UTF-8?Q?one?= and =?UTF-8?Q?two?=  "), "Test? one and two  ");
}


BOOST_AUTO_TEST_CASE(mixed_encoding_filename)
{
    mailio::message msg;
    msg.parse("From: sender@example.org\r\n"
        "Content-Disposition: attachment; filename=\"=?UTF-8?B?VGVzdC5q?= =?UTF-8?Q?pg?=\"\r\n"
        "\r\n"
        "data\r\n");
    BOOST_CHECK(msg.name() == "Test.jpg");
}
