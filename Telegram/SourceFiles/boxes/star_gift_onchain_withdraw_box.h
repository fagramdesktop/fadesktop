/*
This file is part of FAgram Desktop,
the unofficial desktop client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/fagramdesktop/fadesktop/blob/dev/LEGAL
*/
#pragma once

namespace ChatHelpers {
class Show;
} // namespace ChatHelpers

namespace Ui {

void WithdrawOnchainGiftOffer(
	std::shared_ptr<ChatHelpers::Show> show,
	FullMsgId itemId);

} // namespace Ui
